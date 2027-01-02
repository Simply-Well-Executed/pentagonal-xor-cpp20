// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_Q_REPLAY.hpp"
namespace R=PRINTEXAS::Q_REPLAY;
namespace C=R::C;
namespace A=R::A;
namespace D=R::D;
using U=R::U;
constexpr auto OK=R::STATUS::VERIFIED_CHECKPOINT;
constexpr auto BAD=R::STATUS::INVALID;
void field(C::RECORD& r,unsigned word,U value) {
    for(unsigned i=0;i<8;++i)r.bytes[word*8+i]=static_cast<unsigned char>((value>>(8*i))&255);
}
void reseal(C::RECORD& r) {field(r,r.size/8-1,C::digest(r,r.size-8));}
bool rejects(C::RECORD r,unsigned word,U value) {
    field(r,word,value);reseal(r);
    return R::decode(r,1,1).status==BAD;
}
int main(){
    const D::ENDPOINT e{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(e);
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt receipt{5,15,qeaser::STATUS::PASS};
    auto empty=C::encode(Q,1,1);
    if(empty.size!=112||R::decode(empty,1,1).status!=OK)return 1;
    if(Q.enqueue(receipt,pdf,15,1,1,0)!=D::STATE::ACCEPTED||
       Q.enqueue(receipt,pdf,15,2,2,0)!=D::STATE::ACCEPTED)return 2;
    auto record=C::encode(Q,1,1);
    auto view=R::decode(record,1,1);
    if(record.size!=224||view.status!=OK||view.account.queue.pending!=2||
       view.pending[0].buffer!=1||view.pending[1].sequence!=2||
       R::recovery_admission(view)!=R::STATUS::HOLD)return 3;
    if(R::decode(record,2,1).status!=BAD||R::decode(record,1,2).status!=BAD)return 4;
    for(unsigned i=0;i<record.size;++i)
        for(unsigned bit=0;bit<8;++bit){
            auto bad=record;bad.bytes[i]^=static_cast<unsigned char>(1U<<bit);
            if(R::decode(bad,1,1).status!=BAD)return 5;
        }
    for(unsigned n=0;n<record.size;++n){
        auto bad=record;bad.size=n;
        if(R::decode(bad,1,1).status!=BAD)return 6;
    }
    // Recompute checksum deliberately: exercise semantic gates independently.
    if(!rejects(record,0,0)||!rejects(record,1,2)||!rejects(record,4,0)||
       !rejects(record,6,3)||!rejects(record,9,100)||
       !rejects(record,13,0)||!rejects(record,14,0)||!rejects(record,15,1)||
       !rejects(record,16,14)||!rejects(record,17,99)||!rejects(record,18,16)||
       !rejects(record,19,1)||!rejects(record,20,1)||!rejects(record,21,1))return 7;
    A::JOB job{};
    if(Q.transfer(job)!=D::STATE::ACCEPTED)return 8;
    auto stage=C::encode(Q,1,1);
    view=R::decode(stage,1,1);
    if(view.status!=OK||view.occupied!=1||view.active[0].stage!=1||
       !rejects(stage,26,2)||!rejects(stage,21,2))return 9;
    if(Q.dispatch(0,1)!=D::STATE::ACCEPTED||
       R::decode(C::encode(Q,1,1),1,1).active[0].stage!=3)return 10;
    if(Q.observe({e,1,1,7,0,false})!=D::STATE::ACCEPTED||
       R::decode(C::encode(Q,1,1),1,1).active[0].stage!=7)return 11;
    D::COMPLETION done{};
    if(Q.retire(0,1,done)!=D::STATE::COMPLETE)return 12;
    view=R::decode(C::encode(Q,1,1),1,1);
    if(view.status!=OK||view.active[0].stage!=15||view.account.failed!=1)return 13;
    if(Q.recycle(0,1)!=D::STATE::ACCEPTED)return 14;
    view=R::decode(C::encode(Q,1,1),1,1);
    if(view.status!=OK||view.occupied||view.account.queue.pending!=1)return 15;
    A::PRINT_COORDINATOR full(e);
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,pdf,15,1,i+1ULL,i)!=D::STATE::ACCEPTED)return 16;
    for(unsigned i=0;i<D::LANES;++i)
        if(full.transfer(job)!=D::STATE::ACCEPTED)return 17;
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,pdf,15,2,i+100ULL,i)!=D::STATE::ACCEPTED)return 18;
    auto maximum=C::encode(full,1,1);
    view=R::decode(maximum,1,1);
    if(maximum.size!=112+198*56||view.status!=OK||view.occupied!=99||
       view.account.in_flight!=99||view.account.queue.pending!=99)return 19;
    for(unsigned i=0;i<D::LANES;++i)
        if(view.active[i].lane!=i||view.active[i].buffer!=i+1ULL||
           view.pending[i].buffer!=i+100ULL)return 20;
    return R::recovery_admission(view)==R::STATUS::HOLD?0:21;
}
