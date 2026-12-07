// SPDX-License-Identifier: 0BSD
#pragma once
#include "CLULYING.hpp"
namespace THAILON_LOT01 {
using U=unsigned long long;
struct Cursor { U epoch, last; bool active; };
enum class Verdict { accepted, hold, rejected };
constexpr Verdict advance(Cursor& c,U epoch,U q) noexcept {
 if(!c.active||!epoch||epoch!=c.epoch||!q)return Verdict::rejected;
 if(q<=c.last)return Verdict::rejected;
 if(q-c.last!=1)return Verdict::hold;
 c.last=q;return Verdict::accepted;
}
constexpr unsigned owner(U q) noexcept {return TWERK::owner(q);}
constexpr bool agrees(U q) noexcept {
 if(!q)return false;
 auto t=CLULYING::tick(q);
 return t.valid&&t.numerator==q&&t.denominator==600&&
 (t.phase==QUANTUM_NIC::Phase::JERK)==(owner(q)==1);
}
constexpr bool fixtures() noexcept {
 Cursor c{1,0,true};
 for(U q=1;q<=600;++q){
 if(!agrees(q)||advance(c,1,q)!=Verdict::accepted)return false;
 }
 if(c.last!=600||advance(c,1,600)!=Verdict::rejected||
 advance(c,2,601)!=Verdict::rejected||advance(c,1,602)!=Verdict::hold||
 c.last!=600||advance(c,1,601)!=Verdict::accepted)return false;
 Cursor end{1,~0ULL-1,true};
 return advance(end,1,~0ULL)==Verdict::accepted&&
 advance(end,1,0)==Verdict::rejected&&agrees(~0ULL)&&!agrees(0);
}
static_assert(fixtures());
static_assert(CLULYING::target_hz*CLULYING::phases==CLULYING::event_rate);
static_assert(CLULYING::helium_palladium&&!CLULYING::helium_resistor&&!CLULYING::helium_battery&&!CLULYING::helium_gpu);
// Per-stream logical cursor only; no scheduler, wall clock or concurrency claim.
// Missing tick HOLD preserves last accepted state; replay never mutates cursor.
// Physical phase offset, jitter and resonator remain unqualified.
inline constexpr bool native_verified=false, physical_verified=false;
}
