// SPDX-License-Identifier: 0BSD
#pragma once
#include "toolong_q62_core.hpp"
#include "slidingtoolong.hpp"
#include "FOLDINGTOOLONG.hpp"
#include "ATOMICTOOLONG.hpp"
namespace EXACTTOOLONG {
namespace S=swe::slidingtoolong;
namespace F=FOLDINGTOOLONG;
namespace A=ATOMICTOOLONG;
namespace T=TOOLONGFRACTIONS;
struct MOLECULE { F::RECEIPT fold{}; A::RECEIPT atom{}; S::Register3Watch fraction{},symbol{}; bool valid{}; };
constexpr bool BOND(S::Register3Watch p,S::uint64_t word,S::uint32_t tag) noexcept {
    if(!S::PING(p)||S::JOIN(p)!=word||p.lane_tag!=tag)return false;
    for(unsigned b=8;b<=24;b+=8)if(!S::ROUNDTRIP(word,tag,b))return false;
    return true;
}
constexpr S::uint64_t PACK(F::MASKS m) noexcept {
    return S::uint64_t(m.numerator)|(S::uint64_t(m.denominator)<<12)|(S::uint64_t(m.nonzero)<<24);
}
constexpr MOLECULE OBSERVE(unsigned n,T::U64 rank,unsigned key) noexcept {
    const auto f=F::FOLDTOOLONGFRACTIONS(n,rank);
    const auto a=A::OBSERVE(key);
    const auto p=S::PACK(PACK(f.folded),0xF001u),q=S::PACK(a.display,0xA001u);
    return {f,a,p,q,f.folded.valid&&A::VALIDATE(A::HUALAO(a))&&BOND(p,PACK(f.folded),0xF001u)&&BOND(q,a.display,0xA001u)};
}
inline T::RESULT REALIZE(unsigned n,T::U64 rank,unsigned key,const T::BINDINGS& b) {
    if(!OBSERVE(n,rank,key).valid)return {};
    const auto f=F::REALIZATION(n,rank,b),t=T::REALIZATION(n,rank,b);
    if(f.status!=t.status)return {};
    if(f.status==T::STATUS::EXACT&&!(f.value==t.value))return {};
    return f;
}
static_assert(OBSERVE(3,0,A::H::E::NORTH_KEY).valid);
static_assert(OBSERVE(3,1,A::H::E::NORTH_KEY).valid);
static_assert(!OBSERVE(13,0,A::H::E::NORTH_KEY).valid);
static_assert(PACK(F::right.folded)!=PACK(F::left.folded));
}
namespace DRYWETLAB {
// DRY: discrete witness. WET: supplied exact rational bindings; no physical chemistry.
using EXACTTOOLONG::OBSERVE;
using EXACTTOOLONG::REALIZE;
}
