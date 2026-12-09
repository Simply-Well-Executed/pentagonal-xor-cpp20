// SPDX-License-Identifier: 0BSD
#pragma once

// G/SHARP LADDERDI pass 02/09: independent per-bit complement verification.
// No authentication, encryption, runtime or external dependencies.
// Initial flags are hypotheses, not native qualification receipts.
namespace SWE::OCTADI::G_SHARP {
using U=unsigned;using B=unsigned char;
static_assert(sizeof(U)==4&&B(256)==0);
enum class STRATEGY:U {TOP,BOTTOM,BRIDGE};
constexpr bool transform(STRATEGY s,int v,B& out) noexcept {
    if(v<0||v>255)return false;
    switch(s){
      case STRATEGY::TOP:out=B(0x96^(0x69^v));return true;
      case STRATEGY::BOTTOM:out=B(255-v);return true;
      case STRATEGY::BRIDGE:out=B(v^255);return true;
      default:return false;
    }
}
inline bool TOP = true;
inline bool BOTTOM = true;
inline bool BRIDGE = true;
inline bool CHEEK = true;
inline bool INTEGRITY() noexcept {
    return TOP && BOTTOM && BRIDGE && CHEEK;
}
// CHEEK does not call G, subtract from 255, or XOR with 255.
// Each of eight paired bits must sum to exactly one.
constexpr bool CHECK_CHEEK(int source,int observed) noexcept {
    if(source<0||source>255||observed<0||observed>255)return false;
    U a=static_cast<U>(source),b=static_cast<U>(observed);
    for(U i=0;i<8;++i){
        if(a%2u+b%2u!=1u)return false;
        a/=2u;b/=2u;
    }
    return true;
}
enum class STATE:unsigned char {INVALID,CONTRADICTED,EXACT};
struct RECEIPT {
    STATE state{STATE::INVALID};
    B top{},bottom{},bridge{};
    bool top_match{},bottom_match{},bridge_match{},cheek_match{};
};
constexpr RECEIPT INSPECT(int source,int observed) noexcept {
    RECEIPT r{};
    if(source<0||source>255||observed<0||observed>255)return r;
    r.top_match=transform(STRATEGY::TOP,source,r.top)&&r.top==observed;
    r.bottom_match=transform(STRATEGY::BOTTOM,source,r.bottom)&&r.bottom==observed;
    r.bridge_match=transform(STRATEGY::BRIDGE,source,r.bridge)&&r.bridge==observed;
    r.cheek_match=CHECK_CHEEK(source,observed);
    r.state=r.top_match&&r.bottom_match&&r.bridge_match&&r.cheek_match?
        STATE::EXACT:STATE::CONTRADICTED;
    return r;
}
constexpr bool QUALIFY(int source,int observed) noexcept {
    return INSPECT(source,observed).state==STATE::EXACT;
}
// Explicit cumulative qualification; invalid input does not mutate flags.
// Serialized caller only. No implicit reset after a contradiction.
inline STATE OBSERVE(int source,int observed) noexcept {
    const auto r=INSPECT(source,observed);
    if(r.state==STATE::INVALID)return r.state;
    TOP=TOP&&r.top_match;
    BOTTOM=BOTTOM&&r.bottom_match;
    BRIDGE=BRIDGE&&r.bridge_match;
    CHEEK=CHEEK&&r.cheek_match;
    return r.state;
}
static_assert(QUALIFY(93,162));
static_assert(QUALIFY(219,36)&&!QUALIFY(219,32));
static_assert(QUALIFY(0,255)&&QUALIFY(255,0));
static_assert(!QUALIFY(-1,0)&&!QUALIFY(0,256));
}
