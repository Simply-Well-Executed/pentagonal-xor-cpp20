// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_QEASER_DRIVER.hpp"
namespace A=PRINTEXAS::QEASER_DRIVER;
namespace D=DIRVE_PRIME;
int main() {
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt r{5,15,qeaser::STATUS::PASS};
    const D::ENDPOINT endpoint{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    D::PIPELINE pipe(endpoint);
    A::PRINT_QUEUE Q{};
    A::JOB job{};
    for(unsigned i=0;i<D::LANES;++i)
        if(Q.enqueue(r,pdf,15,endpoint,1,i+1ULL,i)!=D::STATE::ACCEPTED) return 1;
    if(Q.pending()!=D::LANES ||
       Q.enqueue(r,pdf,15,endpoint,2,1000,0)!=D::STATE::BUSY) return 2;
    // Drain and refill each slot: queue stays full and wraps its physical index.
    for(unsigned round=1;round<=3;++round) {
        for(unsigned i=0;i<D::LANES;++i) {
            const D::U id=(round-1ULL)*D::LANES+i+1;
            if(Q.transfer(pipe,job)!=D::STATE::ACCEPTED ||
               job.request.sequence!=round||job.request.lane!=i||
               job.request.buffer_id!=id||job.length!=15) return 3;
            if(pipe.dispatch(i,round)!=D::STATE::ACCEPTED) return 4;
            D::COMPLETION bad{endpoint,round,id+1,15,i,true},out{};
            if(pipe.observe(bad)!=D::STATE::CONTRADICTED) return 5;
            D::COMPLETION done{endpoint,round,id,15,i,true};
            if(pipe.observe(done)!=D::STATE::ACCEPTED ||
               pipe.retire(i,round,out)!=D::STATE::COMPLETE ||
               !out.success||out.buffer_id!=id||out.bytes!=15||
               pipe.recycle(i,round)!=D::STATE::ACCEPTED) return 6;
            if(round<3 &&
               Q.enqueue(r,pdf,15,endpoint,round+1,id+D::LANES,i)!=D::STATE::ACCEPTED)
                return 7;
        }
        if(Q.pending()!=(round<3?D::LANES:0)) return 8;
    }
    if(Q.transfer(pipe,job)!=D::STATE::HOLD) return 9;
    // Pipeline watermark rejects replay even after retirement and recycle.
    if(Q.enqueue(r,pdf,15,endpoint,3,1000,0)!=D::STATE::ACCEPTED ||
       Q.transfer(pipe,job)!=D::STATE::CONTRADICTED||Q.pending()!=1) return 10;
    // A rejected head remains pending; no silent discard or bypass.
    if(Q.transfer(pipe,job)!=D::STATE::CONTRADICTED||Q.pending()!=1) return 11;
    return A::queue_fixture()?0:12;
}
// Synthetic framing fixture, not a valid full PDF or physical printer test.
// Buffer IDs model descriptor custody, not distinct physical allocations.
