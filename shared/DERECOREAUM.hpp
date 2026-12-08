// SPDX-License-Identifier: 0BSD
#pragma once
#include "SENTAGOIDAL.hpp"
namespace DERECOREAUM {
using namespace themostjigwithalonga;
struct WITNESS {
 JIG source,YIN,YANG;
 bool NICE,KIND,REVERSIBLE,valid;
};
constexpr bool SAME(JIG a,JIG b) noexcept {
 return a.X==b.X&&a.Y==b.Y&&a.H==b.H&&
 a.EXPONENT==b.EXPONENT&&a.valid==b.valid;
}
constexpr WITNESS EXECUTE(JIG e) noexcept {
 WITNESS w{e,e,e,false,false,false,false};
 if(!INVARIANT(e))return w;
 w.YANG=STEPUP(e);
 w.YIN=STEPDOWN(e);
 w.NICE=INVARIANT(w.YANG)&&INVARIANT(w.YIN);
 if(!w.NICE)return w;
 w.KIND=SAME(w.source,e);
 const auto left=STEPUP(w.YIN);
 const auto right=STEPDOWN(w.YANG);
 w.REVERSIBLE=SAME(left,e)&&SAME(right,e);
 w.valid=w.NICE&&w.KIND&&w.REVERSIBLE;
 return w;
}
static_assert(EXECUTE(ORIGIN).valid);
static_assert(EXECUTE(ORIGIN).YANG.EXPONENT==1);
static_assert(EXECUTE(ORIGIN).YIN.EXPONENT==-1);
static_assert(!EXECUTE({3,4,5,MAX_EXP,true}).valid);
static_assert(!EXECUTE({3,4,5,MIN_EXP,true}).valid);
// Independent logical paths, serial constexpr reference.
// No claim of cryptographic encryption or authenticated provenance.
}
