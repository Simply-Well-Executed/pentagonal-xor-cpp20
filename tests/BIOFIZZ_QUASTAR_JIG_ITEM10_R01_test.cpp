/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
namespace G=M::C::T;
using U=M::U;using W=M::W;using P=M::Pole;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(P::north)==1ULL&&U(P::south)==2ULL&&U(P::east)==3ULL&&U(P::west)==4ULL);
static_assert(U(M::Actor::buf33)==1ULL&&U(M::Actor::vec9a)==2ULL&&U(M::Actor::sixndy)==3ULL);
// Literal ordered relation, independent of production duplicate/range loops.
// Columns are Buf33, Vec9a, 6ndy; none is a privileged assignment.
constexpr U valid[6][3]={
 {1ULL,2ULL,3ULL},{1ULL,3ULL,2ULL},{2ULL,1ULL,3ULL},
 {2ULL,3ULL,1ULL},{3ULL,1ULL,2ULL},{3ULL,2ULL,1ULL}
};
constexpr U tokens[12]={
 0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,0xffffffffULL,
 0x100000001ULL,0x100000002ULL,0x100000003ULL,1ULL<<63ULL,~0ULL
};
constexpr bool expected(U a,U b,U c) noexcept {
 for(const auto& row:valid)if(a==row[0]&&b==row[1]&&c==row[2])return true;
 return false;
}
constexpr M::Topology canonical(U a,U b,U c) noexcept {
 return {{static_cast<P>(a),static_cast<P>(b),static_cast<P>(c)},P::west,24LL,32LL,40LL,true};
}
constexpr bool same(const M::Topology& a,const M::Topology& b) noexcept {
 for(U i=0ULL;i<3ULL;++i)if(a.poles[i]!=b.poles[i])return false;
 return a.ground==b.ground&&a.x==b.x&&a.y==b.y&&a.h==b.h&&a.crosshair_aligned==b.crosshair_aligned;
}
constexpr bool matrix(U seed) noexcept {
 if(seed>=8ULL)return false;
 const M::Topology malformed{{P::west,P::west,static_cast<P>(~0ULL)},P::north,-24LL,0LL,-40LL,false};
 const M::Topology prior=seed<6ULL?canonical(valid[seed][0],valid[seed][1],valid[seed][2]):
  seed==6ULL?M::Topology{}:malformed;
 U positives=0ULL,negatives=0ULL;
 for(U a:tokens)for(U b:tokens)for(U c:tokens){
  const P p[3]={static_cast<P>(a),static_cast<P>(b),static_cast<P>(c)};
  auto out=prior;
  const bool yes=expected(a,b,c);
  if(M::topology(p,out)!=yes)return false;
  if(!same(out,yes?canonical(a,b,c):prior))return false;
  if(yes)++positives;else ++negatives;
 }
 return positives==6ULL&&negatives==1722ULL;
}
// Angle theta is measured from the positive x leg, opposite the y leg.
// Raw rational fields are checked before exact cross products.
constexpr bool trig() noexcept {
 G::Tri t{};
 if(!G::original(t)||t.x!=24LL||t.y!=32LL||t.hypotenuse!=40LL||t.area!=384LL)return false;
 const auto s=t.sin_theta,c=t.cos_theta,q=t.tan_theta;
 if(s.n!=32LL||s.d!=40LL||c.n!=24LL||c.d!=40LL||q.n!=32LL||q.d!=24LL)return false;
 return t.x*t.x+t.y*t.y==t.hypotenuse*t.hypotenuse&&
  2LL*t.area==t.x*t.y&&
  5LL*s.n==4LL*s.d&&5LL*c.n==3LL*c.d&&3LL*q.n==4LL*q.d&&
  s.n*s.n*c.d*c.d+c.n*c.n*s.d*s.d==s.d*s.d*c.d*c.d&&
  q.n*s.d*c.n==q.d*s.n*c.d;
}
constexpr bool flags() noexcept {
 return !M::SIXNDY_NUMERIC_DEFINED&&!M::NINE_DIMENSIONS_DEFINED&&
 !M::PHYSICAL_TIMING_DEFINED&&!M::PHYSICAL_RF_VERIFIED&&
 M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE;
}
static_assert(flags());
static_assert(trig());
// Compile-time anchors cover all valid permutations and a retained invalid output.
constexpr bool anchors() noexcept {
 M::Topology out{};
 for(const auto& row:valid){
  const P p[3]={static_cast<P>(row[0]),static_cast<P>(row[1]),static_cast<P>(row[2])};
  if(!M::topology(p,out)||!same(out,canonical(row[0],row[1],row[2])))return false;
 }
 const auto prior=out;
 const P west[3]={P::north,P::south,P::west};
 const P repeated[3]={P::north,P::north,P::east};
 return !M::topology(west,out)&&same(out,prior)&&
  !M::topology(repeated,out)&&same(out,prior);
}
static_assert(anchors());
}
int main(){
 if(!flags())return 1;
 if(!trig())return 2;
 volatile U start=0ULL;
 const U first=start%8ULL;
 for(U i=0ULL;i<8ULL;++i)if(!matrix((first+i)%8ULL))return 3;
 return flags()?0:4;
}
