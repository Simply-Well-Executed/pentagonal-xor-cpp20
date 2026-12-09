// SPDX-License-Identifier: 0BSD
#include "../include/PHYSIOLOGY_CELLULAR_PAYLOAD.hpp"
namespace P=BOOLEANSTAR::ENGINE::PHYSIOLOGY;
namespace X=P::CELLULAR_INTEGRITY;
namespace B=X::PAYLOAD;
namespace T=P::T;
namespace D=X::I::D;
namespace N=X::S::R::S::N;
namespace Q=X::S::Q;
using X::SYSTEM;
using TS=T::STATE;
struct FIXTURE {
    X::EVIDENCE evidence{};
    X::S::R::SOURCE source{};
    X::S::R::S::MODULE module{};
    B::BYTES bytes{};
};
constexpr FIXTURE fixture(X::KEY k) noexcept {
    FIXTURE f{};
    auto& e=f.evidence;
    e.cell=X::C::EXAMPLE.original;
    e.cell.destination=X::C::DESTINATION::SECRETORY;
    e.signal={k.receipt,k.ref.layer,true,true,true,true,true,true,false};
    const auto key=X::scope(k);
    e.integrity={D::BEGIN(key),{D::C::OUTCOME::SUCCESS,D::C::OUTCOME::SUCCESS,true},key,k.receipt,true};
    for(unsigned i=0;i<D::COUNT;++i)e.integrity.discovery.receipts[i]=
        {key,static_cast<D::DOMAIN>(i),true,true,{D::O::STATE::PASS,D::O::STATE::PASS},
         {D::C::OUTCOME::SUCCESS,D::C::OUTCOME::SUCCESS,true}};
    e.trace=::swe::deca_sigma::run(2.0);
    f.source={key,k.receipt,k.ref.generation,k.ref.layer,k.receipt,X::S::R::S::TOPIC::PURPOSE,0,0,true,true};
    auto& m=f.module;
    m.topic=f.source.topic;m.claim_id=k.receipt;m.revision_id=k.ref.generation;m.protocol_id=k.ref.layer;
    m.cornerstone={{N::CHECK::PASS,1},{N::CHECK::PASS,2},{N::CHECK::PASS,3}};
    for(unsigned i=0;i<4;++i)m.evidence.lane[i]={i+10,i+20,k.receipt,i+30,N::SOURCE_KIND::SYNTHETIC,N::FINDING::SUPPORTS,true,true};
    m.practice={N::CHECK::PASS,40};m.independent_demonstration={N::CHECK::PASS,41};m.methodology_review={N::CHECK::PASS,42};
    // Literal independent known-answer bytes: (4,2), (2,1), (6,2).
    f.bytes.data[0]=4;f.bytes.data[4]=2;
    f.bytes.data[12]=2;f.bytes.data[16]=1;
    f.bytes.data[24]=6;f.bytes.data[28]=2;
    return f;
}
template<unsigned N> constexpr bool enqueue(Q::QUEUE<N>& q,X::KEY k) noexcept {
    auto event=Q::FIXTURE(k.receipt,1,Q::PHASE::WAITING);
    event.workload=k.ref.generation;event.fingerprint.continuity.protocol=k.ref.layer;
    return q.SUBMIT(event,Q::ENCODE(event),{::swe::alonz::JigEvidence::IndependentlyVerified,true})==Q::RESULT::ACCEPTED;
}
int main(){
    static B::STRICT_ORGANISM body(128,100);
    T::REF ref{};T::TICKET ticket{};
    if(body.submit(SYSTEM::NERVOUS,4,{T::FRAME::I_FRAME,{},{},100},ref)!=TS::EXACT)return 1;
    auto input=X::C::EXAMPLE.original;input.destination=X::C::DESTINATION::SECRETORY;
    if(body.admit(SYSTEM::NERVOUS,ref,128,60,input,ticket)!=TS::EXACT)return 2;
    X::KEY k{SYSTEM::NERVOUS,ref,ticket.lease};
    auto f=fixture(k);Q::QUEUE<4> q;
    if(!enqueue(q,k))return 3;
    auto route=B::route(k,f.evidence,f.source,q,f.module);
    if(route.signal.indication!=X::S::INDICATION::ELIGIBLE||
       X::inspect(k,f.evidence,route).golgeye!=X::G::STATE::REVIEWABLE||
       X::inspect(k,f.evidence,route).state!=X::REVIEW::REVIEWABLE)return 4;
    B::BYTES oracle{},encoded{};
    if(!B::oracle(input,oracle)||!B::encode(X::C::OBSERVE(input),encoded)||
       !B::same(oracle,f.bytes)||!B::same(encoded,f.bytes))return 5;
    // Exhaustively mutate each of the 288 payload bits; no settlement allowed.
    P::COLON_RECYCLER disposition{{64,32},32,0};
    for(unsigned i=0;i<36;++i)for(unsigned j=0;j<8;++j){
        auto altered=f.bytes;altered.data[i]^=static_cast<unsigned char>(1u<<j);
        if(body.complete(k.system,ticket,30,f.evidence,f.source,q,f.module,altered,true,disposition,false)!=TS::CONTRADICTED)return 6;
    }
    auto wrong=f.source;wrong.ticket++;
    if(body.complete(k.system,ticket,30,f.evidence,wrong,q,f.module,f.bytes,true,disposition,false)!=TS::HOLD)return 7;
    auto module=f.module;module.claim_id++;
    if(body.complete(k.system,ticket,30,f.evidence,f.source,q,module,f.bytes,true,disposition,false)!=TS::HOLD)return 8;
    auto substituted=f.evidence;
    substituted.cell.source=::SWE::TRYSTED::FIXTURE.route[0];
    B::BYTES replacement{};if(!B::oracle(substituted.cell,replacement))return 9;
    if(body.complete(k.system,ticket,30,substituted,f.source,q,f.module,replacement,true,disposition,false)!=TS::CONTRADICTED)return 10;
    if(body.complete(k.system,ticket,30,f.evidence,f.source,q,f.module,f.bytes,false,disposition,false)!=TS::HOLD||
       body.alive()!=1||body.budget().reserved!=60||!body.audit())return 11;
    if(body.complete(k.system,ticket,30,f.evidence,f.source,q,f.module,f.bytes,true,disposition,false)!=TS::EXACT||
       body.alive()||body.balance().retained!=32||body.budget().spent!=30||!body.audit())return 12;
    X::M::LYSOSOME l{k.system,ref,16,2};X::KEY rk{k.system,ref,l.sequence};
    auto r=fixture(rk);Q::QUEUE<4> rq;if(!enqueue(rq,rk))return 13;
    auto altered=r.bytes;altered.data[35]^=1;
    if(body.recycle(l,r.evidence,r.source,rq,r.module,altered,true)!=P::STATE::CONTRADICTED||
       body.recycle(l,r.evidence,r.source,rq,r.module,r.bytes,true)!=P::STATE::EXACT||
       body.recycle(l,r.evidence,r.source,rq,r.module,r.bytes,true)!=P::STATE::INVALID||
       body.balance().retained!=16||!body.audit())return 14;
    return 0;
}
