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
#include "../shared/BIOFIZZ/BIOFIZZ_ACTOR_QUILT_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::ACTOR_QUILT_R01;
namespace Q=A::Q;namespace T=A::T;namespace C=A::C;
using W=A::W;using U=A::U;
constexpr bool same(Q::Ratio a,W n,W d) noexcept {return a.n==n&&a.d==d;}
constexpr bool powers() noexcept {
 Q::Quilt w{};
 constexpr W q[]={0LL,1LL,-1LL,2LL,-2LL,55108LL,-55108LL,55109LL,-55109LL,
 3037000499LL,-3037000499LL,3037000500LL,-3037000500LL,Q::MAX_Q,-Q::MAX_Q};
 constexpr W d[]={1LL,55108LL,55109LL,Q::MAX_D};
 for(W n:q)for(W den:d){
  const W m=n<0LL?-n:n;
  const bool j=m<=3037000499LL&&den<=3037000499LL;
  const bool k=m<=55108LL&&den<=55108LL;
  if(!Q::evaluate({n,den},w)||!same(w.signed_q,n,den)||
     !same(w.jacket.base,n,den)||!same(w.quilt.base,n,den)||
     w.jacket.exponent!=2ULL||w.quilt.exponent!=4ULL||
     w.inside!=(n<=0LL)||w.seam!=(n==0LL)||
     w.jacket.expanded_available!=j||w.quilt.expanded_available!=k)return false;
  if(j&&!same(w.jacket.expanded,m*m,den*den))return false;
  if(k&&!same(w.quilt.expanded,(m*m)*(m*m),(den*den)*(den*den)))return false;
 }
 return !Q::evaluate({Q::MAX_Q+1LL,1LL},w)&&same(w.signed_q,-Q::MAX_Q,Q::MAX_D)&&
 !Q::evaluate({0LL,0LL},w)&&same(w.signed_q,-Q::MAX_Q,Q::MAX_D)&&
 !Q::evaluate({-9223372036854775807LL-1LL,1LL},w)&&same(w.signed_q,-Q::MAX_Q,Q::MAX_D);
}
constexpr bool plane() noexcept {
 Q::Aperture w{};
 for(W x=-10LL;x<=10LL;++x)for(W y=-10LL;y<=10LL;++y)for(W r=1LL;r<=10LL;++r){
  const W q=x*x+y*y-r*r;
  if(!Q::aperture(x,y,r,w)||w.x!=x||w.y!=y||w.radius!=r||
     !same(w.geometry.signed_q,q,1LL)||!same(w.geometry.jacket.expanded,q*q,1LL)||
     !same(w.geometry.quilt.expanded,q*q*q*q,1LL)||
     !w.geometry.jacket.expanded_available||!w.geometry.quilt.expanded_available||
     w.geometry.inside!=(x*x+y*y<=r*r)||w.geometry.seam!=(x*x+y*y==r*r))return false;
 }
 return !Q::aperture(101LL,0LL,1LL,w)&&w.x==10LL&&w.y==10LL&&w.radius==10LL&&
 !Q::aperture(0LL,0LL,0LL,w)&&w.radius==10LL;
}
constexpr A::Request base() noexcept {
 return {1ULL,{21ULL,22ULL,23ULL},23LL,{T::Pole::north,T::Pole::south,T::Pole::east},
 T::Operation::beacon_ka,T::Wireless::n,T::Wireless::g,
 {1ULL,1ULL,2ULL,{11ULL,12ULL,13ULL,14ULL},
 {{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},45LL},
 45LL,2LL,{0LL,1LL},0LL,1000000LL,true}};
}
constexpr bool actors() noexcept {
 constexpr U permutations[6][3]={{1ULL,2ULL,3ULL},{1ULL,3ULL,2ULL},{2ULL,1ULL,3ULL},
 {2ULL,3ULL,1ULL},{3ULL,1ULL,2ULL},{3ULL,2ULL,1ULL}};
 A::Witness w{};
 for(const auto& poles:permutations)for(U mode=1ULL;mode<=2ULL;++mode)
 for(W tilt=-1LL;tilt<=1LL;++tilt){
  auto in=base();
  for(U i=0ULL;i<3ULL;++i)in.poles[i]=T::Pole(poles[i]);
  if(mode==1ULL){in.operation=T::Operation::passive_k;in.from=T::Wireless{};in.to=T::Wireless{};}
  in.coordination.mirror_slope={tilt,3LL};
  const bool caught=tilt==0LL;
  if(!A::evaluate(in,w)||w.source.cycle!=1ULL||
     w.buf33.source!=21ULL||w.vec9a.source!=22ULL||w.sixndy.source!=23ULL||
     U(w.buf33.pole)!=poles[0]||U(w.vec9a.pole)!=poles[1]||U(w.sixndy.pole)!=poles[2]||
     w.buf33.tx.n!=69LL||w.buf33.tx.d!=1LL||w.buf33.inverse.n!=69LL||w.buf33.inverse.d!=3LL||
     w.vec9a.rx.n!=-23LL||w.vec9a.rx.d!=3LL||w.vec9a.inverse.n!=-69LL||w.vec9a.inverse.d!=3LL||
     w.sixndy.ground!=T::Pole::west||!w.sixndy.crosshair_aligned||w.sixndy.numeric_defined||
     w.sixndy.jig_x!=24LL||w.sixndy.jig_y!=32LL||w.sixndy.jig_h!=40LL||
     w.coordination.modeled_catch!=caught||w.vec9a.return_geometry.inside!=caught||
     w.modeled_exchange!=(mode==2ULL&&caught))return false;
  const W d=9LL-tilt*tilt,x=270LL*tilt,q=x*x-4LL*d*d;
  if(!same(w.vec9a.return_geometry.signed_q,q,d*d))return false;
 }
 auto in=base();if(!A::evaluate(in,w)||!w.modeled_exchange)return false;
 const auto retained=[&]() constexpr noexcept {return w.modeled_exchange&&w.source.cycle==1ULL&&
  w.sixndy.source==23ULL&&w.vec9a.rx.n==-23LL&&w.buf33.tx.n==69LL;};
 in.actor_sources[2]=0ULL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.actor_sources[2]=22ULL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.actor_sources[2]=13ULL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.poles[2]=T::Pole::west;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.poles[2]=in.poles[0];if(A::evaluate(in,w)||!retained())return false;
 in=base();in.prime_magnitude=9LL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.cycle=0ULL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.coordination.catch_endpoint=3ULL;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.from=T::Wireless::g;if(A::evaluate(in,w)||!retained())return false;
 in=base();in.coordination.distance_m=100LL;in.coordination.cast.range=100LL;
 in.coordination.mirror_slope={99LL,100LL};
 return A::evaluate(in,w)&&!w.modeled_exchange&&
 !w.vec9a.return_geometry.jacket.expanded_available&&
 !w.vec9a.return_geometry.quilt.expanded_available&&w.sixndy.source==23ULL;
}
constexpr bool anchors() noexcept {
 Q::Aperture a{},b{};A::Witness w{};
 return Q::aperture(0LL,0LL,2LL,a)&&Q::aperture(2LL,2LL,2LL,b)&&
 a.geometry.inside&&!b.geometry.inside&&a.geometry.quilt.expanded.n==256LL&&
 b.geometry.quilt.expanded.n==256LL&&A::evaluate(base(),w)&&w.modeled_exchange&&
 !w.sixndy.numeric_defined;
}
static_assert(anchors());
static_assert(!A::SIXNDY_NUMERIC_DEFINED&&!A::PHYSICAL_RF_VERIFIED&&!A::PAYLOAD_AUTHORIZED&&A::RELEASE_HOLD);
}
int main(){
 volatile U run=1ULL;
 if(run!=1ULL)return 1;
 if(!powers())return 2;
 if(!plane())return 3;
 if(!actors())return 4;
 return 0;
}
