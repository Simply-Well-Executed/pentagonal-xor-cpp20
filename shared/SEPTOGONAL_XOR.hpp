// SPDX-License-Identifier: 0BSD
#pragma once
#include "SIGNAL.hpp"
// Seven-stage reversible word transport. XOR is not authentication or encryption.
namespace SWE::SEPTOGONAL_XOR {
using U=unsigned long long;
inline constexpr unsigned SIDES=7, WIDTH=9, CAPACITY=4782969;
enum class STAGE : unsigned char { SOURCE, CODEC, TRANSPORT, RECONSTRUCTION, VALIDATION, SIGNAL, COREAO };
inline constexpr STAGE ROUTE[SIDES]={STAGE::SOURCE,STAGE::CODEC,STAGE::TRANSPORT,STAGE::RECONSTRUCTION,STAGE::VALIDATION,STAGE::SIGNAL,STAGE::COREAO};
struct COORDINATE { unsigned axis[SIDES]; };
constexpr unsigned ID(const COORDINATE& c) noexcept {
    unsigned v=0;
    for(unsigned i=0;i<SIDES;++i) { if(c.axis[i]>=WIDTH)return 0; v=v*WIDTH+c.axis[i]; }
    return v+1;
}
constexpr COORDINATE LOCATE(unsigned id) noexcept {
    COORDINATE c{};
    if(!id || id>CAPACITY) { for(auto& x:c.axis)x=WIDTH; return c; }
    --id;
    for(unsigned i=SIDES;i>0;--i) { c.axis[i-1]=id%WIDTH; id/=WIDTH; }
    return c;
}
struct RECEIPT {
    U source_id, protocol_id, original, mask[SIDES], trace[SIDES+1];
};
constexpr RECEIPT TING(U original,const U (&mask)[SIDES],U source_id,U protocol_id) noexcept {
    RECEIPT r{source_id,protocol_id,original,{},{}};
    r.trace[0]=original;
    for(unsigned i=0;i<SIDES;++i) { r.mask[i]=mask[i]; r.trace[i+1]=r.trace[i]^mask[i]; }
    return r;
}
constexpr U TONG(const RECEIPT& r) noexcept {
    U v=r.trace[SIDES];
    for(unsigned i=SIDES;i>0;--i)v^=r.mask[i-1];
    return v;
}
constexpr bool PING(const RECEIPT& r) noexcept {
    if(!r.source_id||!r.protocol_id||r.trace[0]!=r.original)return false;
    for(unsigned i=0;i<SIDES;++i)if((r.trace[i]^r.mask[i])!=r.trace[i+1])return false;
    return TONG(r)==r.original;
}
constexpr bool QUALIFY() noexcept {
    const U mask[SIDES]{1,2,4,8,16,32,64};
    auto r=TING(107,mask,1,2);
    if(!PING(r)||TONG(r)!=107)return false;
    r.trace[3]^=1;
    return !PING(r);
}
static_assert(QUALIFY());
static_assert(ID(LOCATE(CAPACITY))==CAPACITY);
static_assert(ID(LOCATE(0))==0);
inline constexpr bool REPLACES_PENTAGONAL=false;
inline constexpr bool XOR_AUTHENTICATES_SOURCE=false;
inline constexpr bool NETWORK_TRANSPORT=false;
}
