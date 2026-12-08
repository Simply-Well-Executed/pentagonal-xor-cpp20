// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_RETORQUE.hpp"
namespace SWE::NETWORK_PRIME::GOLDFOLD {
namespace T=RETORQUE;
namespace R=T::R;
namespace P=T::P;
namespace K=T::K;
namespace C=T::C;
// New candidate protocol: 9 phases x 9 witness faults + composite.
inline constexpr unsigned COUNT=82, WINDOW=5;
constexpr K::WITNESS FAULT(K::WITNESS w,unsigned fault) noexcept {
    switch(fault){
    case 0:w.protocol=0;break;
    case 1:w.authorized=false;break;
    case 2:w.provenance=false;break;
    case 3:w.case_id=0;break;
    case 4:w.phase=K::PHASE::CLOSED;break;
    case 5:w.essential_services_preserved=false;break;
    case 6:w.postcondition=false;break;
    case 7:w.record_id=0;break;
    case 8:w.review_id=w.record_id;break;
    }
    return w;
}
constexpr bool FIXTURE(unsigned index) noexcept {
    if(index>=COUNT)return false;
    constexpr auto V=R::EVIDENCE::VERIFIED;
    C::SESSION session(1,2);
    const P::FRAME first{1,2,1,9};
    if(session.TRANSFER(first,{first,V,V,V},{R::HEARTSTAR,1,V},
        {R::HEARTSTAR,1,R::METAL_TONGUE::RESPONSE::VALID,V},107,65).restored!=107)return false;
    auto corrupt=MPEG_LAB::TX(107,65,2);corrupt.symbol^=1;
    T::CASE c({{1,2,2,9},1,107,65,corrupt},7,index+1);
    for(unsigned phase=0;phase<9;++phase){
        const K::WITNESS w{static_cast<K::PHASE>(phase),7,index+1,
            100+phase,200+phase,true,true,true,true};
        if(index==81?phase%3==0:phase==index/9){
            auto bad=w;bad.record_id=300+phase;bad.review_id=400+phase;
            bad=FAULT(bad,index==81?phase:index%9);
            if(c.REVIEW(bad)||session.CHECKPOINT()!=1||c.READY())return false;
        }
        if(!c.REVIEW(w)||session.CHECKPOINT()!=1)return false;
    }
    if(!c.READY()||c.TRACE().count!=(index==81?12u:10u)||
       c.ORIGINAL().observed.symbol!=corrupt.symbol)return false;
    const P::FRAME f{1,2,3,9};
    const P::WITNESS w{f,V,V,V};
    const R::METAL_TONGUE::TX tx{R::HEARTSTAR,3,V};
    const R::METAL_TONGUE::RX rx{R::HEARTSTAR,3,R::METAL_TONGUE::RESPONSE::VALID,V};
    if(c.RETRY(session,f,{f,R::EVIDENCE::UNKNOWN,V,V},tx,rx).signal!=R::SIGNAL::HOLD||
       session.CHECKPOINT()!=1)return false;
    return c.RETRY(session,f,w,tx,rx).restored==107&&session.CHECKPOINT()==3&&
        c.RETRY(session,f,w,tx,rx).signal==R::SIGNAL::HOLD;
}
constexpr bool BATCH(unsigned start) noexcept {
    if(start>=COUNT)return false;
    for(unsigned i=start;i<COUNT&&i-start<WINDOW;++i)if(!FIXTURE(i))return false;
    return true;
}
static_assert(BATCH(0));
static_assert(BATCH(80));
inline bool PROOFING() noexcept {
    for(unsigned i=0;i<COUNT;i+=WINDOW)if(!BATCH(i))return false;
    return true;
}
}
