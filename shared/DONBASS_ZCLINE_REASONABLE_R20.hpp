/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_ZCLINE_BRIDGE_R19.hpp"
// Logical route folding; no physical cable loads or numerical spiral assumed.
namespace SWE::DONBASS::BUF33::REASONABLE_R20 {
namespace Z=::SWE::DONBASS::BUF33::ZCLINE_R19;
enum class OP:unsigned { EMPTY,PUSH,CRIMP,UZUMAKI };
struct EVENT {
 OP op{OP::EMPTY};
 unsigned from{},to{},ordinal{};
};
inline constexpr EVENT PLAN[5]={
 {OP::PUSH,8,9,0},
 {OP::CRIMP,6,3,0},
 {OP::UZUMAKI,0,0,1},
 {OP::UZUMAKI,0,0,2},
 {OP::UZUMAKI,0,0,3}
};
// Zero endpoint fields on UZUMAKI mean whole composite, not BASE0.
constexpr bool same(EVENT a,EVENT b) noexcept {
 return a.op==b.op&&a.from==b.from&&a.to==b.to&&a.ordinal==b.ordinal;
}
struct STATE {
 Z::BRIDGE source=Z::ROUTE;
 EVENT history[5]{};
 unsigned completed{};
};
constexpr bool valid(const STATE& s) noexcept {
 if(!Z::valid(s.source)||s.completed>5)return false;
 for(unsigned i=0;i<5;++i)
  if(!same(s.history[i],i<s.completed?PLAN[i]:EVENT{}))return false;
 return true;
}
constexpr bool advance(STATE& s,EVENT e) noexcept {
 if(!valid(s)||s.completed==5||!same(e,PLAN[s.completed]))return false;
 STATE next=s;
 next.history[next.completed]=e;++next.completed;
 s=next;return true;
}
struct JEWLA {
 STATE custody{};
 bool formed{};
};
inline constexpr char NAME[]="REASONABLE";
constexpr bool finish(const STATE& s,JEWLA& out) noexcept {
 if(!valid(s)||s.completed!=5)return false;
 out={s,true};return true;
}
constexpr bool consistent(const JEWLA& j) noexcept {
 return j.formed&&valid(j.custody)&&j.custody.completed==5;
}
// Reconstruct original logical bridge, not a claim of physical inverse crimp.
constexpr bool recover(const JEWLA& j,Z::BRIDGE& out) noexcept {
 if(!consistent(j))return false;
 out=j.custody.source;return true;
}
constexpr bool construct(JEWLA& out) noexcept {
 STATE s{};
 for(auto e:PLAN)if(!advance(s,e))return false;
 return finish(s,out);
}
constexpr bool fixture() noexcept {
 STATE s{};JEWLA j{};
 if(finish(s,j)||j.formed||advance(s,PLAN[1])||s.completed)return false;
 if(!advance(s,PLAN[0])||advance(s,PLAN[0])||s.completed!=1)return false;
 if(!advance(s,PLAN[1])||advance(s,PLAN[3])||s.completed!=2)return false;
 for(unsigned i=2;i<5;++i)if(!advance(s,PLAN[i]))return false;
 if(advance(s,PLAN[4])||!finish(s,j)||!consistent(j))return false;
 Z::BRIDGE b{};
 if(!recover(j,b)||!Z::valid(b))return false;
 auto corrupted=j;corrupted.custody.history[1].to=9;
 if(consistent(corrupted)||recover(corrupted,b)||!Z::valid(b))return false;
 return Z::P::partner(3)==3&&Z::P::partner(9)==9&&
        Z::P::partner(8)==2&&Z::P::partner(6)==5;
}
static_assert(fixture());
inline constexpr bool NUMERIC_UZUMAKI_DEFINED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
