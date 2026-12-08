// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_PRIVY.hpp"
#include "ERROR_RECOVERY.hpp"
namespace SWE::NETWORK_PRIME::RETORQUE {
namespace R=::NETWORK_PRIME::INTEGRITY_ROLLUP;
namespace P=R::GLONASS::PRIVY_PIPELINE;
namespace C=PRIVY_CONSUMER;
namespace K=SWE::physical_sciences::ERROR_RECOVERY::KGB;
namespace X=K::EXECUTOR;
using U=R::U64;
struct FAILURE {
    P::FRAME scope;
    U checkpoint;
    unsigned source,light;
    MPEG_LAB::RECEIPT observed;
};
// A recovery record is a synthetic witness, not proof of operational release.
constexpr bool VALID_FAILURE(const FAILURE& f) noexcept {
    return f.scope.route&&f.scope.revision&&f.scope.sequence>f.checkpoint&&
        f.scope.level>=1&&f.scope.level<=16&&f.source<256&&f.light<256&&
        (MPEG_LAB::RX(f.observed,f.scope.sequence)!=f.source||
         f.observed.source!=f.source||f.observed.light!=f.light||
         !MPEG_LAB::UNCOMPUTE(f.observed,f.scope.sequence));
}
class CASE final {
    const FAILURE failure_;
    X::CHECKPOINT trace_;
    bool valid_,retried_=false;
public:
    constexpr CASE(FAILURE f,U protocol,U case_id) noexcept:
        failure_(f),trace_{protocol,case_id,{},0},
        valid_(VALID_FAILURE(f)&&protocol&&case_id){}
    CASE(const CASE&)=delete;
    CASE& operator=(const CASE&)=delete;
    constexpr FAILURE ORIGINAL() const noexcept {return failure_;}
    constexpr X::CHECKPOINT TRACE() const noexcept {return trace_;}
    constexpr bool REVIEW(const K::WITNESS& w) noexcept {
        if(!valid_||retried_)return false;
        const auto old=X::RESTORE(trace_);
        if(!old.valid||old.state.phase==K::PHASE::CLOSED||old.state.rejected>=5)return false;
        // Reused record/review identifiers cannot qualify another phase.
        for(unsigned i=0;i<trace_.count;++i){
            const auto& prior=trace_.history[i];
            if(w.record_id==prior.record_id||w.record_id==prior.review_id||
               w.review_id==prior.record_id||w.review_id==prior.review_id)return false;
        }
        const auto next=X::RUN(trace_,&w,1);
        if(!next.valid||next.consumed!=1)return false;
        trace_=next.checkpoint;
        return X::RESTORE(trace_).state.accepted==old.state.accepted+1;
    }
    constexpr bool READY() const noexcept {
        const auto r=X::RESTORE(trace_);
        return valid_&&!retried_&&r.valid&&r.state.phase==K::PHASE::CLOSED&&r.state.accepted==9;
    }
    // Explicitly requested new synthetic transfer, not automatic retry.
    // Fresh external witnesses still required by the existing consumer.
    constexpr C::RESULT RETRY(C::SESSION& session,P::FRAME f,P::WITNESS w,
        R::METAL_TONGUE::TX tx,R::METAL_TONGUE::RX rx) noexcept {
        if(f.level>=17||!R::PRIVY::CELLS(f.level))return {R::SIGNAL::STOP,256};
        if(!READY()||session.CHECKPOINT()!=failure_.checkpoint||
           f.route!=failure_.scope.route||f.revision!=failure_.scope.revision||
           f.level!=failure_.scope.level||f.sequence<=failure_.scope.sequence)return {};
        const auto out=session.TRANSFER(f,w,tx,rx,failure_.source,failure_.light);
        if(out.signal==R::SIGNAL::ACK)retried_=true;
        return out;
    }
};
constexpr bool FIXTURE() noexcept {
    constexpr auto V=R::EVIDENCE::VERIFIED;
    C::SESSION s(1,2);
    auto bad=MPEG_LAB::TX(107,65,1);bad.symbol^=1;
    CASE c({{1,2,1,9},0,107,65,bad},7,8);
    const P::FRAME f{1,2,2,9};
    const P::WITNESS w{f,V,V,V};
    const R::METAL_TONGUE::TX tx{R::HEARTSTAR,2,V};
    const R::METAL_TONGUE::RX rx{R::HEARTSTAR,2,R::METAL_TONGUE::RESPONSE::VALID,V};
    if(c.RETRY(s,f,w,tx,rx).signal!=R::SIGNAL::HOLD||s.CHECKPOINT()!=0)return false;
    for(unsigned i=0;i<9;++i){
        const K::WITNESS step{static_cast<K::PHASE>(i),7,8,10+i,100+i,true,true,true,true};
        if(!c.REVIEW(step)||c.REVIEW(step))return false;
    }
    if(!c.READY()||c.TRACE().count!=9||c.ORIGINAL().observed.symbol!=bad.symbol)return false;
    if(c.RETRY(s,{1,2,2,17},w,tx,rx).signal!=R::SIGNAL::STOP)return false;
    if(c.RETRY(s,f,{f,R::EVIDENCE::UNKNOWN,V,V},tx,rx).signal!=R::SIGNAL::HOLD||
       s.CHECKPOINT()!=0)return false;
    if(c.RETRY(s,f,w,tx,rx).restored!=107||s.CHECKPOINT()!=2||c.READY())return false;
    return c.RETRY(s,f,w,tx,rx).signal==R::SIGNAL::HOLD;
}
static_assert(FIXTURE());
inline constexpr bool OPERATIONAL_RELEASE_AUTHORIZED=false;
}
