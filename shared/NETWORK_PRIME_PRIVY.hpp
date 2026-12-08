// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME.hpp"
#include "../NETWORK_PRIME_INTEGRITY.hpp"

namespace SWE::NETWORK_PRIME::PRIVY_CONSUMER {
namespace R=::NETWORK_PRIME::INTEGRITY_ROLLUP;
namespace P=R::GLONASS::PRIVY_PIPELINE;
struct RESULT {
    R::SIGNAL signal=R::SIGNAL::HOLD;
    unsigned restored=256;
};
// One session per route and revision. Caller must serialize and retain custody.
// In-memory high water mark only; no persistent or cryptographic replay defense.
class SESSION final {
    R::U64 route_,revision_,last_=0;
public:
    constexpr SESSION(R::U64 route,R::U64 revision) noexcept:
        route_(route),revision_(revision){}
    SESSION(const SESSION&)=delete;
    SESSION& operator=(const SESSION&)=delete;
    constexpr RESULT TRANSFER(P::FRAME f,P::WITNESS w,
        R::METAL_TONGUE::TX tx,R::METAL_TONGUE::RX rx,
        unsigned source,unsigned light) noexcept {
        const auto gate=P::TONGUE(f,w,tx,rx);
        if(gate!=R::SIGNAL::ACK)return {gate,256};
        if(f.route!=route_||f.revision!=revision_||f.sequence<=last_||
           source>=256||light>=256)return {};
        const auto receipt=MPEG_LAB::TX(source,light,f.sequence);
        const auto restored=MPEG_LAB::RX(receipt,f.sequence);
        if(restored!=source||!MPEG_LAB::UNCOMPUTE(receipt,f.sequence))
            return {R::SIGNAL::NACK,256};
        last_=f.sequence;
        return {R::SIGNAL::ACK,restored};
    }
    constexpr R::U64 CHECKPOINT() const noexcept {return last_;}
};
constexpr bool FIXTURE() noexcept {
    constexpr auto V=R::EVIDENCE::VERIFIED;
    SESSION s(1,2);
    for(unsigned n=1;n<=18;++n){
        const P::FRAME f{1,2,n,n};
        const P::WITNESS w{f,V,V,V};
        const R::METAL_TONGUE::TX tx{R::HEARTSTAR,n,V};
        const R::METAL_TONGUE::RX rx{R::HEARTSTAR,n,R::METAL_TONGUE::RESPONSE::VALID,V};
        const auto r=s.TRANSFER(f,w,tx,rx,107,65);
        if(n<=16){
            if(r.signal!=R::SIGNAL::ACK||r.restored!=107||s.CHECKPOINT()!=n)return false;
            if(s.TRANSFER(f,w,tx,rx,107,65).signal!=R::SIGNAL::HOLD)return false;
        }else if(r.signal!=R::SIGNAL::STOP||s.CHECKPOINT()!=16)return false;
    }
    const P::FRAME f{1,2,19,9};
    const P::WITNESS w{f,V,V,V};
    const R::METAL_TONGUE::TX tx{R::HEARTSTAR,19,V};
    const R::METAL_TONGUE::RX rx{R::HEARTSTAR,19,R::METAL_TONGUE::RESPONSE::VALID,V};
    return s.TRANSFER(f,{f,R::EVIDENCE::UNKNOWN,V,V},tx,rx,107,65).signal==R::SIGNAL::HOLD&&
        s.TRANSFER(f,w,tx,rx,256,65).signal==R::SIGNAL::HOLD&&
        s.CHECKPOINT()==16&&s.TRANSFER(f,w,tx,rx,107,65).restored==107&&s.CHECKPOINT()==19;
}
static_assert(FIXTURE());
}
