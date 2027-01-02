// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_Q_REPLAY_R03.hpp"
namespace R=PRINTEXAS::Q_REPLAY_R03;
namespace E=R::E;
namespace A=E::A;
namespace D=R::D;
namespace H=R::H;
using U=R::U;
constexpr auto OK=R::STATUS::VERIFIED_CHECKPOINT;
constexpr auto BAD=R::STATUS::INVALID;
void word(E::RECORD& r,unsigned offset,U v){
    for(unsigned i=0;i<8;++i)r.bytes[offset+i]=static_cast<unsigned char>((v>>(8*i))&255);
}
bool seal(E::RECORD& r){
    H::Stream s;H::Digest h{};
    if(!s.update(r.bytes,r.size-32)||!s.finish(h))return false;
    for(unsigned i=0;i<32;++i)r.bytes[r.size-32+i]=h.bytes[i];
    return true;
}
bool reject(E::RECORD r,unsigned offset,U v){
    word(r,offset,v);return seal(r)&&R::decode(r,1,1).status==BAD;
}
int main(){
    const D::ENDPOINT e{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(e);
    // Equal-length, distinct synthetic payloads with identical framing.
    constexpr char a[]="%PDF-1.4\nA%%EOF\n";
    constexpr char b[]="%PDF-1.4\nB%%EOF\n";
    constexpr char z[]="%PDF-1.4\n\0%%EOF\n";
    constexpr qeaser::receipt receipt{5,16,qeaser::STATUS::PASS};
    auto empty=E::encode(Q,1,1);
    if(empty.size!=992||R::decode(empty,1,1).status!=OK)return 1;
    if(Q.enqueue(receipt,a,16,1,1,3)!=D::STATE::ACCEPTED||
       Q.enqueue(receipt,b,16,1,2,0)!=D::STATE::ACCEPTED||
       Q.enqueue(receipt,z,16,2,3,3)!=D::STATE::ACCEPTED)return 2;
    A::JOB job{};
    if(!Q.pending_at(0,job)||!A::payload_matches(job,a,16)||
       A::payload_matches(job,b,16)||A::payload_matches(job,a,15))return 3;
    if(Q.transfer(job)!=D::STATE::ACCEPTED||Q.transfer(job)!=D::STATE::ACCEPTED)return 4;
    auto record=E::encode(Q,1,1);
    auto v=R::decode(record,1,1);
    if(record.size!=1256||v.status!=OK||!E::matches(record,Q,1,1)||
       v.inner.inner.occupied!=2||v.inner.inner.account.queue.pending!=1)return 5;
    if(!R::payload_matches(v,true,0,b,16)||!R::payload_matches(v,true,1,a,16)||
       !R::payload_matches(v,false,0,z,16)||R::payload_matches(v,true,0,a,16)||
       R::payload_matches(v,false,0,a,16)||R::payload_matches(v,false,0,z,15)||
       R::payload_matches(v,false,1,z,16)||R::payload_matches(v,true,99,a,16)||
       R::payload_matches(v,true,0,nullptr,16))return 6;
    for(unsigned i=0;i<16;++i){
        char changed[16]{};
        for(unsigned k=0;k<16;++k)changed[k]=a[k];
        for(unsigned bit=0;bit<8;++bit){
            changed[i]=static_cast<char>(static_cast<unsigned char>(a[i])^(1U<<bit));
            if(R::payload_matches(v,true,1,changed,16))return 7;
        }
    }
    for(unsigned i=0;i<record.size;++i)
        for(unsigned bit=0;bit<8;++bit){
            auto bad=record;bad.bytes[i]^=static_cast<unsigned char>(1U<<bit);
            if(R::decode(bad,1,1).status!=BAD)return 8;
        }
    for(unsigned n=0;n<record.size;++n){
        auto bad=record;bad.size=n;
        if(R::decode(bad,1,1).status!=BAD)return 9;
    }
    if(!reject(record,0,0)||!reject(record,8,2)||!reject(record,16,~U(0))||
       !reject(record,24,0)||R::decode(record,2,1).status!=BAD||
       R::decode(record,1,2).status!=BAD)return 10;
    // An attacker can reseal an unkeyed digest. Structural validity alone
    // cannot authenticate the payload bindings or authorize recovery.
    auto altered=record;
    const unsigned digest_start=24+static_cast<unsigned>(R::word(record,16));
    altered.bytes[digest_start]^=1;
    if(!seal(altered))return 11;
    auto w=R::decode(altered,1,1);
    if(w.status!=OK||R::payload_matches(w,false,0,z,16)||
       E::matches(altered,Q,1,1)||R::recovery_admission(w)!=R::STATUS::HOLD)return 12;
    A::PRINT_COORDINATOR full(e);
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,a,16,1,i+1ULL,i)!=D::STATE::ACCEPTED)return 13;
    for(unsigned i=0;i<D::LANES;++i){
        if(full.transfer(job)!=D::STATE::ACCEPTED||full.dispatch(i,1)!=D::STATE::ACCEPTED||
           full.observe({e,1,i+1ULL,16,i,true})!=D::STATE::ACCEPTED)return 14;
    }
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,b,16,2,i+100ULL,i)!=D::STATE::ACCEPTED)return 15;
    auto maximum=E::encode(full,1,1);
    v=R::decode(maximum,1,1);
    if(maximum.size!=E::MAX_ENCODED||v.status!=OK||!E::matches(maximum,full,1,1)||
       v.inner.inner.occupied!=99||v.inner.inner.account.queue.pending!=99)return 16;
    for(unsigned i=0;i<D::LANES;++i)
        if(!R::payload_matches(v,true,i,a,16)||!R::payload_matches(v,false,i,b,16)||
           R::payload_matches(v,true,i,b,16))return 17;
    return R::recovery_admission(v)==R::STATUS::HOLD?0:18;
}
