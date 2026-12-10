// SPDX-License-Identifier: 0BSD
#include "../include/PHYSIOLOGY_CELLULAR_INTEGRITY.hpp"
namespace P=BOOLEANSTAR::ENGINE::PHYSIOLOGY;
namespace X=P::CELLULAR_INTEGRITY;
namespace T=P::T;
using X::SYSTEM;using S=T::STATE;
namespace D=X::I::D;
namespace O=D::O;
namespace C=D::C;
constexpr X::EVIDENCE fixture(X::KEY k) noexcept {
    X::EVIDENCE e{};
    e.cell=X::C::EXAMPLE.original;
    e.cell.destination=X::C::DESTINATION::CYTOSOL;
    e.signal={k.receipt,k.ref.layer,true,true,true,true,true,true,false};
    auto key=X::scope(k);
    e.integrity={D::BEGIN(key),{C::OUTCOME::SUCCESS,C::OUTCOME::SUCCESS,true},key,k.receipt,true};
    for(unsigned i=0;i<D::COUNT;++i)e.integrity.discovery.receipts[i]=
        {key,static_cast<D::DOMAIN>(i),true,true,{O::STATE::PASS,O::STATE::PASS},
         {C::OUTCOME::SUCCESS,C::OUTCOME::SUCCESS,true}};
    e.trace=::swe::deca_sigma::run(2.0);
    return e;
}

int main(){
    static X::ORGANISM body(128,100);
    T::REF a{};T::TICKET t{};
    if(body.submit(SYSTEM::NERVOUS,1,{T::FRAME::I_FRAME,{},{},100},a)!=S::EXACT||
       body.admit(SYSTEM::NERVOUS,a,128,60,t)!=S::EXACT)return 1;
    X::KEY k{SYSTEM::NERVOUS,a,t.lease};
    auto e=fixture(k);X::S::COMPOSITION route{};
    if(X::inspect(k,e,route).state!=X::REVIEW::REVIEWABLE)return 2;
    auto bad=e;bad.signal.contradiction=true;
    if(X::inspect(k,bad,route).state!=X::REVIEW::CONTRADICTED)return 3;
    bad=e;bad.trace.stages[5]+=0.25;
    if(X::inspect(k,bad,route).state!=X::REVIEW::CONTRADICTED)return 4;
    bad=e;bad.integrity.discovery.receipts[0].optimization.clean=O::STATE::FAIL;
    if(X::inspect(k,bad,route).state!=X::REVIEW::CONTRADICTED)return 5;
    bad=e;bad.cell.destination=X::C::DESTINATION::SECRETORY;
    if(X::inspect(k,bad,route).state!=X::REVIEW::HOLD)return 6;
    bad=e;bad.cell.boundary_open=false;
    if(X::inspect(k,bad,route).state!=X::REVIEW::HOLD)return 7;
    bad=e;bad.integrity.receipt++;
    if(X::inspect(k,bad,route).state!=X::REVIEW::HOLD)return 8;
    P::COLON_RECYCLER disposition{{64,32},32,0};
    if(body.complete(SYSTEM::NERVOUS,t,30,e,route,false,disposition,false)!=S::HOLD||
       body.complete(SYSTEM::NERVOUS,t,30,bad,route,true,disposition,false)!=S::HOLD||
       body.alive()!=1||body.budget().reserved!=60||!body.audit())return 9;
    if(body.complete(SYSTEM::NERVOUS,t,30,e,route,true,disposition,false)!=S::EXACT||
       body.alive()!=0||body.budget().spent!=30||body.balance().retained!=32||!body.audit())return 10;
    X::M::LYSOSOME l{SYSTEM::NERVOUS,a,16,2};
    auto recycle=fixture({l.system,l.ref,l.sequence});
    if(body.recycle(l,e,route,true)!=P::STATE::HOLD||
       body.recycle(l,recycle,route,false)!=P::STATE::HOLD||
       body.recycle(l,recycle,route,true)!=P::STATE::EXACT||
       body.recycle(l,recycle,route,true)!=P::STATE::INVALID||
       body.balance().retained!=16||body.budget().spent!=30||!body.audit())return 11;
    l.sequence=3;recycle=fixture({l.system,l.ref,l.sequence});
    if(body.recycle(l,recycle,route,true)!=P::STATE::EXACT||
       body.balance().free!=128||!body.audit())return 12;
    return 0;
}
