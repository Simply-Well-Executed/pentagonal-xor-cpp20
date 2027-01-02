// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_Q_REPLAY_R02.hpp"
namespace R=PRINTEXAS::Q_REPLAY_R02;
namespace E=R::E;
namespace C=R::C;
namespace A=E::A;
namespace D=R::D;
using U=R::U;
constexpr auto OK=R::R::STATUS::VERIFIED_CHECKPOINT;
constexpr auto BAD=R::R::STATUS::INVALID;
void word(C::RECORD& r,unsigned offset,U v){
    for(unsigned i=0;i<8;++i)r.bytes[offset+i]=static_cast<unsigned char>((v>>(8*i))&255);
}
void seal(C::RECORD& r){word(r,r.size-8,C::digest(r,r.size-8));}
bool reject(C::RECORD r,unsigned offset,U v){
    word(r,offset,v);seal(r);return R::decode(r,1,1).status==BAD;
}
int main(){
    const D::ENDPOINT e{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(e);
    constexpr char pdf[]="%PDF-1.4\n%%EOF\n";
    constexpr qeaser::receipt receipt{5,15,qeaser::STATUS::PASS};
    auto empty=E::encode(Q,1,1);
    if(empty.size!=936||R::decode(empty,1,1).status!=OK)return 1;
    A::JOB j{};
    if(Q.enqueue(receipt,pdf,15,8,1,0)!=D::STATE::ACCEPTED||
       Q.transfer(j)!=D::STATE::ACCEPTED||Q.dispatch(0,8)!=D::STATE::ACCEPTED||
       Q.observe({e,8,1,7,0,false})!=D::STATE::ACCEPTED)return 2;
    auto record=E::encode(Q,1,1);
    auto view=R::decode(record,1,1);
    if(view.status!=OK||view.watermark[0]!=8||!view.completion[0].present||
       view.completion[0].success||view.completion[0].bytes!=7||
       R::recovery_admission(view)!=R::R::STATUS::HOLD)return 3;
    constexpr unsigned marks=24+112+56, completion=marks+99*8;
    if(record.size!=completion+24+8)return 4;
    for(unsigned i=0;i<record.size;++i)
        for(unsigned bit=0;bit<8;++bit){
            auto bad=record;bad.bytes[i]^=static_cast<unsigned char>(1U<<bit);
            if(R::decode(bad,1,1).status!=BAD)return 5;
        }
    for(unsigned n=0;n<record.size;++n){
        auto bad=record;bad.size=n;
        if(R::decode(bad,1,1).status!=BAD)return 6;
    }
    if(!reject(record,0,0)||!reject(record,8,1)||!reject(record,16,~U(0))||
       !reject(record,24,0)||!reject(record,marks,7)||!reject(record,marks+8,1)||
       !reject(record,completion,1)||!reject(record,completion+8,16)||
       !reject(record,completion+16,2)||!reject(record,completion+16,1))return 7;
    if(R::decode(record,2,1).status!=BAD||R::decode(record,1,2).status!=BAD)return 8;
    D::COMPLETION done{};
    if(Q.retire(0,8,done)!=D::STATE::COMPLETE)return 9;
    view=R::decode(E::encode(Q,1,2),1,2);
    if(view.status!=OK||view.inner.account.failed!=1||!view.completion[0].present)return 10;
    if(Q.recycle(0,8)!=D::STATE::ACCEPTED)return 11;
    view=R::decode(E::encode(Q,1,3),1,3);
    if(view.status!=OK||view.watermark[0]!=8||view.completion[0].present||view.inner.occupied)return 12;
    A::PRINT_COORDINATOR full(e);
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,pdf,15,1,i+1ULL,i)!=D::STATE::ACCEPTED)return 13;
    for(unsigned i=0;i<D::LANES;++i){
        if(full.transfer(j)!=D::STATE::ACCEPTED||full.dispatch(i,1)!=D::STATE::ACCEPTED||
           full.observe({e,1,i+1ULL,15,i,true})!=D::STATE::ACCEPTED)return 14;
    }
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,pdf,15,2,i+100ULL,i)!=D::STATE::ACCEPTED)return 15;
    auto maximum=E::encode(full,1,1);
    view=R::decode(maximum,1,1);
    if(maximum.size!=14400||view.status!=OK||view.inner.occupied!=99||
       view.inner.account.in_flight!=99||view.inner.account.queue.pending!=99)return 16;
    for(unsigned i=0;i<D::LANES;++i)
        if(view.watermark[i]!=1||!view.completion[i].present||
           !view.completion[i].success||view.completion[i].bytes!=15)return 17;
    return R::recovery_admission(view)==R::R::STATUS::HOLD?0:18;
}
