/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_AXYZY_G_R01.hpp"
// JOINT: related typed quantities, not numeric equality or identity merging.
// Educational dimensionless family g(x)=a*x+b, h(x)=x*x, a>0 integer.
// Source worksheet GH and HG are special a=2,b=6. No physical inference.
namespace GLONASS::BIOFIZZ::JOINT_R01 {
namespace B=AXYZY_G_R01;
using L=B::L;
struct TRIANGLE {
 L height{},golden_second{},vampire_second{},slope{},vertex_num{},vertex_den{};
};
constexpr bool same(TRIANGLE a,TRIANGLE b) noexcept {
 return a.height==b.height&&a.golden_second==b.golden_second&&
 a.vampire_second==b.vampire_second&&a.slope==b.slope&&
 a.vertex_num==b.vertex_num&&a.vertex_den==b.vertex_den;
}
// Recover from two independent quantities on the explicit positive-integer
// slope profile. Retain exact vertex fraction -b/a, not rounded or truncated.
// Bounds are a local illustrative contract, not a general polynomial solver.
constexpr bool triangle(L height,L vampire_second,TRIANGLE& out) noexcept {
 if(height<-256||height>256||vampire_second<2||vampire_second>512)return false;
 for(L a=1;a<=16;++a){
  if(2*a*a!=vampire_second)continue;
  const TRIANGLE t{height,2*a,vampire_second,a,-height,a};
  // b*K_G + z*K_V = 0, checked in rational numerator space.
  if(t.height*t.golden_second*t.vertex_den+
     t.vertex_num*t.vampire_second!=0)return false;
  out=t;return true;
 }
 return false;
}
struct JOINT { B::RECORD gh{},hg{}; TRIANGLE relation{}; };
constexpr bool same(const JOINT& a,const JOINT& b) noexcept {
 return B::same(a.gh,b.gh)&&B::same(a.hg,b.hg)&&same(a.relation,b.relation);
}
// Independent expected seeds bind each original record. Both execution modes
// can evaluate either composition; GOLDEN/GH and VAMPIRE/HG are worksheet labels.
constexpr bool join(B::A_SEED expected_gh,B::A_SEED expected_hg,
 const B::RECORD& gh,const B::RECORD& hg,JOINT& out) noexcept {
 if(expected_gh.kind!=B::CASE::GH||expected_hg.kind!=B::CASE::HG||
    !B::verify(expected_gh,gh)||!B::verify(expected_hg,hg))return false;
 if(gh.A.q16!=0||gh.G.first!=0||hg.G.first!=0||hg.Y1!=0||
    gh.Y1%B::SCALE||gh.G.second%B::SCALE||hg.G.second%B::SCALE)return false;
 TRIANGLE t{};
 if(!triangle(gh.Y1/B::SCALE,hg.G.second/B::SCALE,t)||
    gh.G.second/B::SCALE!=t.golden_second||
    hg.A.q16*t.vertex_den!=16*t.vertex_num)return false;
 const JOINT next{gh,hg,t};
 out=next;return true;
}
constexpr bool evaluate(B::MODE mode,B::A_SEED gh,B::A_SEED hg,JOINT& out) noexcept {
 B::RECORD x{},y{};
 return B::evaluate(mode,gh,x)&&B::evaluate(mode,hg,y)&&join(gh,hg,x,y,out);
}
constexpr bool fixture() noexcept {
 constexpr B::A_SEED a{B::CASE::GH,0,1,2,3,4},b{B::CASE::HG,-48,5,6,3,4};
 JOINT g{},v{};
 if(!evaluate(B::MODE::GOLDEN,a,b,g)||!evaluate(B::MODE::VAMPIRE,a,b,v)||
    !same(g,v)||!same(g.relation,{6,4,8,2,-6,2}))return false;
 const JOINT old=g;
 auto bad=v.hg;++bad.G.second;
 if(join(a,b,v.gh,bad,g)||!same(g,old))return false;
 auto stale=b;++stale.revision;
 if(join(a,stale,v.gh,v.hg,g)||!same(g,old))return false;
 TRIANGLE t{};
 if(!triangle(7,18,t)||!same(t,{7,6,18,3,-7,3}))return false;
 const auto before=t;
 if(triangle(7,8+2,t)||!same(t,before))return false;
 if(triangle(257,8,t)||!same(t,before))return false;
 return B::RELEASE_HOLD;
}
static_assert(fixture());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
} // GLONASS::BIOFIZZ::JOINT_R01
