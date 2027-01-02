// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_QEASER_DRIVER.hpp"
namespace A=PRINTEXAS::QEASER_DRIVER;
namespace D=DIRVE_PRIME;
int main() {
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt r{5,15,qeaser::STATUS::PASS};
    const D::ENDPOINT endpoint{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    D::PIPELINE pipe(endpoint);
    A::PRINT_QUEUE Q{};
    A::JOB job{};
    if(!Q.account().conserved()||Q.account().admitted!=0) return 19;
    for(unsigned i=0;i<D::LANES;++i)
        if(Q.enqueue(r,pdf,15,endpoint,1,i+1ULL,i)!=D::STATE::ACCEPTED) return 1;
    if(Q.pending()!=D::LANES ||
       Q.enqueue(r,pdf,15,endpoint,2,1000,0)!=D::STATE::BUSY) return 2;
    if(!Q.account().conserved()||Q.account().admitted!=99||Q.account().transferred!=0) return 20;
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
        const auto a=Q.account();
        if(!a.conserved()||a.transferred!=round*99ULL||a.cancelled!=0||
           a.admitted!=(round<3?(round+1)*99ULL:297ULL)) return 21;
    }
    if(Q.transfer(pipe,job)!=D::STATE::HOLD) return 9;
    // Pipeline watermark rejects replay even after retirement and recycle.
    if(Q.enqueue(r,pdf,15,endpoint,3,1000,0)!=D::STATE::ACCEPTED ||
       Q.transfer(pipe,job)!=D::STATE::CONTRADICTED||Q.pending()!=1) return 10;
    // A rejected head remains pending; no silent discard or bypass.
    if(Q.transfer(pipe,job)!=D::STATE::CONTRADICTED||Q.pending()!=1) return 11;
    // Explicit recovery of a rejected head; retain its descriptor receipt.
    A::JOB cancelled{};
    if(Q.cancel_head(endpoint,3,1000,0,false,cancelled)!=D::STATE::HOLD ||
       Q.cancel_head(endpoint,3,1001,0,true,cancelled)!=D::STATE::CONTRADICTED ||
       Q.pending()!=1||cancelled.length!=0) return 13;
    if(Q.enqueue(r,pdf,15,endpoint,4,1001,0)!=D::STATE::ACCEPTED) return 14;
    if(Q.cancel_head(endpoint,3,1000,0,true,cancelled)!=D::STATE::COMPLETE ||
       cancelled.request.sequence!=3||cancelled.request.buffer_id!=1000||
       cancelled.length!=15||Q.pending()!=1) return 15;
    if(Q.transfer(pipe,job)!=D::STATE::ACCEPTED ||
       job.request.sequence!=4||job.request.buffer_id!=1001||
       Q.pending()!=0) return 16;
    if(Q.cancel_head(endpoint,4,1001,0,true,cancelled)!=D::STATE::HOLD ||
       cancelled.request.buffer_id!=1000) return 17;
    D::COMPLETION done{endpoint,4,1001,15,0,true},out{};
    if(pipe.dispatch(0,4)!=D::STATE::ACCEPTED ||
       pipe.observe(done)!=D::STATE::ACCEPTED ||
       pipe.retire(0,4,out)!=D::STATE::COMPLETE ||
       !out.success||out.buffer_id!=1001||
       pipe.recycle(0,4)!=D::STATE::ACCEPTED) return 18;
    const auto final=Q.account();
    if(!final.conserved()||final.admitted!=299||final.transferred!=298||
       final.cancelled!=1||final.pending!=0) return 22;
    constexpr D::U max=~D::U(0);
    if(!A::Q_ACCOUNT{max,max-1,1,0}.conserved()||
       A::Q_ACCOUNT{max,max,1,0}.conserved()||
       A::Q_ACCOUNT{0,1,0,0}.conserved()||
       A::Q_ACCOUNT{100,0,0,100}.conserved()) return 23;
    A::PRINT_COORDINATOR coordinator(endpoint);
    A::JOB moved{},removed{};
    D::COMPLETION completion{};
    if(coordinator.enqueue(r,pdf,15,1,2000,0)!=D::STATE::ACCEPTED ||
       coordinator.enqueue(r,pdf,15,1,2001,1)!=D::STATE::ACCEPTED ||
       coordinator.enqueue(r,pdf,15,1,2002,2)!=D::STATE::ACCEPTED ||
       coordinator.transfer(moved)!=D::STATE::ACCEPTED ||
       coordinator.enqueue(r,pdf,15,2,2000,3)!=D::STATE::CONTRADICTED ||
       coordinator.transfer(moved)!=D::STATE::ACCEPTED) return 24;
    auto a=coordinator.account();
    if(!a.conserved()||a.in_flight!=2||a.queue.pending!=1) return 25;
    if(coordinator.cancel_head(1,2002,2,true,removed)!=D::STATE::COMPLETE ||
       coordinator.dispatch(0,1)!=D::STATE::ACCEPTED ||
       coordinator.dispatch(1,1)!=D::STATE::ACCEPTED ||
       coordinator.observe({endpoint,1,2000,15,0,true})!=D::STATE::ACCEPTED ||
       coordinator.observe({endpoint,1,2001,7,1,false})!=D::STATE::ACCEPTED ||
       coordinator.retire(0,1,completion)!=D::STATE::COMPLETE ||
       !completion.success ||
       coordinator.retire(0,1,completion)!=D::STATE::HOLD ||
       coordinator.retire(1,1,completion)!=D::STATE::COMPLETE ||
       completion.success||completion.bytes!=7) return 26;
    a=coordinator.account();
    if(!a.conserved()||a.queue.admitted!=3||a.queue.cancelled!=1||
       a.succeeded!=1||a.failed!=1||a.in_flight!=0||a.queue.pending!=0) return 27;
    if(coordinator.enqueue(r,pdf,15,2,2000,3)!=D::STATE::CONTRADICTED ||
       coordinator.recycle(0,1)!=D::STATE::ACCEPTED ||
       coordinator.recycle(1,1)!=D::STATE::ACCEPTED ||
       coordinator.enqueue(r,pdf,15,2,2000,3)!=D::STATE::ACCEPTED ||
       !coordinator.account().conserved()) return 28;
    return A::queue_fixture()?0:12;
}
// Synthetic framing fixture, not a valid full PDF or physical printer test.
// Buffer IDs model descriptor custody, not distinct physical allocations.
