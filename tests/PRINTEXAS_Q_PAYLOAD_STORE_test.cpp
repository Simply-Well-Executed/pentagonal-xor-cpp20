// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_Q_PAYLOAD_STORE.hpp"
namespace S=PRINTEXAS::Q_PAYLOAD_STORE;
namespace R=S::R;
namespace E=S::E;
namespace A=E::A;
namespace D=R::D;
using Status=S::STATUS;
// Static storage avoids exceeding the default Windows thread stack.
static S::STORE store;
static S::STORE full_store;
static char large[S::CAPACITY+1]{};
int main(){
    const D::ENDPOINT e{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(e);
    constexpr char a[]="%PDF-1.4\nA%%EOF\n";
    constexpr char b[]="%PDF-1.4\nB%%EOF\n";
    constexpr char z[]="%PDF-1.4\n\0%%EOF\n";
    constexpr qeaser::receipt receipt{5,16,qeaser::STATUS::PASS};
    auto empty=R::decode(E::encode(Q,1,1),1,1);
    if(store.complete(empty)!=Status::MATCHED||store.count()!=0)return 1;
    if(Q.enqueue(receipt,a,16,1,1,3)!=D::STATE::ACCEPTED||
       Q.enqueue(receipt,z,16,1,2,0)!=D::STATE::ACCEPTED)return 2;
    auto v=R::decode(E::encode(Q,1,2),1,2);
    if(v.status!=R::STATUS::VERIFIED_CHECKPOINT||store.complete(v)!=Status::HOLD||
       store.admit(v,false,0,b,16)!=Status::CONFLICT||store.count()!=0)return 3;
    if(store.admit(v,false,0,a,16)!=Status::STORED||
       store.admit(v,false,0,a,16)!=Status::MATCHED||
       store.admit(v,false,1,z,16)!=Status::STORED||
       store.complete(v)!=Status::MATCHED||store.count()!=2)return 4;
    char out[16]{};unsigned long n=99;
    out[0]='X';
    if(store.read(v,false,1,out,15,n)!=Status::INVALID||n!=99||out[0]!='X'||
       store.read(v,false,1,out,16,n)!=Status::MATCHED||n!=16)return 5;
    for(unsigned i=0;i<16;++i)if(out[i]!=z[i])return 6;
    A::JOB j{};
    if(Q.transfer(j)!=D::STATE::ACCEPTED)return 7;
    v=R::decode(E::encode(Q,1,3),1,3);
    if(store.complete(v)!=Status::MATCHED||
       store.admit(v,true,0,a,16)!=Status::MATCHED||store.count()!=2)return 8;
    A::PRINT_COORDINATOR conflict(e);
    if(conflict.enqueue(receipt,b,16,1,1,3)!=D::STATE::ACCEPTED)return 9;
    auto changed=R::decode(E::encode(conflict,1,4),1,4);
    if(store.admit(changed,false,0,b,16)!=Status::CONFLICT||
       store.verify(changed,false,0)!=Status::CONFLICT||
       store.complete(changed)!=Status::CONFLICT||store.count()!=2)return 10;
    auto other=R::decode(E::encode(conflict,2,1),2,1);
    if(store.verify(other,false,0)!=Status::HOLD||
       store.admit(other,false,0,b,16)!=Status::STORED||store.count()!=3||
       store.complete(v)!=Status::MATCHED)return 11;
    constexpr char head[]="%PDF-1.4\n",tail[]="%%EOF\n";
    for(unsigned i=0;i<9;++i)large[i]=head[i];
    for(unsigned i=0;i<6;++i)large[S::CAPACITY-5+i]=tail[i];
    A::PRINT_COORDINATOR oversized(e);
    const qeaser::receipt big{5,S::CAPACITY+1,qeaser::STATUS::PASS};
    if(oversized.enqueue(big,large,S::CAPACITY+1,1,1,0)!=D::STATE::ACCEPTED)return 12;
    auto ov=R::decode(E::encode(oversized,3,1),3,1);
    if(store.admit(ov,false,0,large,S::CAPACITY+1)!=Status::HOLD||store.count()!=3)return 13;
    A::PRINT_COORDINATOR full(e);
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,a,16,1,i+1ULL,i)!=D::STATE::ACCEPTED)return 14;
    for(unsigned i=0;i<D::LANES;++i)
        if(full.transfer(j)!=D::STATE::ACCEPTED)return 15;
    for(unsigned i=0;i<D::LANES;++i)
        if(full.enqueue(receipt,b,16,2,i+100ULL,i)!=D::STATE::ACCEPTED)return 16;
    auto fv=R::decode(E::encode(full,4,1),4,1);
    for(unsigned i=0;i<D::LANES;++i){
        if(full_store.admit(fv,true,i,a,16)!=Status::STORED||
           full_store.admit(fv,false,i,b,16)!=Status::STORED)return 17;
    }
    if(full_store.count()!=S::SLOTS||full_store.complete(fv)!=Status::MATCHED||
       full_store.admit(fv,true,0,a,16)!=Status::MATCHED||
       full_store.admit(other,false,0,b,16)!=Status::FULL||
       full_store.complete(fv)!=Status::MATCHED)return 18;
    return S::recovery_admission(full_store,fv)==R::STATUS::HOLD?0:19;
}
