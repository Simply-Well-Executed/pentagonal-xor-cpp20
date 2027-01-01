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
#include "../shared/BIOFIZZ/BIOFIZZ_ENGINE2D3D_SUNLIGHT_R01.hpp"
namespace {
namespace E=GLONASS::BIOFIZZ::ENGINE2D3D_SUNLIGHT_R01;
namespace R=E::R;namespace M=E::M;using U=M::U;using W=M::W;
constexpr U primes[]={2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL,41ULL,43ULL,47ULL,53ULL,59ULL,61ULL};
bool patterns() noexcept {
 M::Pattern w{};R::P::Duplex d{};
 for(U p:primes)for(U a=1ULL;a<p;++a)for(U start=0ULL;start<p;++start){
  if(!M::pattern(p,a,start,p,w)||w.unique_count!=p)return false;
  U seen=0ULL;
  for(U i=0ULL;i<p;++i){
   const auto pair=w.pairs[i];
   if(pair.direct>=p||pair.shadow>=p||pair.direct+pair.shadow!=p-1ULL||
      (seen&(1ULL<<pair.direct)))return false;
   seen|=1ULL<<pair.direct;
  }
 }
 for(U p=2ULL;p<=61ULL;++p){
  U expected=0ULL;for(U q:primes)if(q>=p){expected=q;break;}
  if(!R::next_prine(p,d)||d.prine!=W(expected)||d.prime_negative!=-W(expected))return false;
 }
 if(!M::pattern(7ULL,5ULL,0ULL,5ULL,w)||w.unique_count!=5ULL||w.unique_mask!=107ULL)return false;
 return !M::pattern(9ULL,5ULL,0ULL,5ULL,w)&&w.p==7ULL&&
 !M::pattern(7ULL,0ULL,0ULL,5ULL,w)&&w.unique_count==5ULL;
}
constexpr bool geometry() noexcept {
 M::Intersection h{};M::Reflection r{};
 const M::Segment s{{0LL,0LL,10LL},{0LL,0LL,0LL}};
 if(!M::intersect(s,{{-1LL,-1LL,3LL},{1LL,1LL,5LL}},h)||!h.blocked||
 h.enter.n*h.exit.d>h.exit.n*h.enter.d)return false;
 if(!M::intersect(s,{{0LL,0LL,3LL},{1LL,1LL,5LL}},h)||!h.blocked)return false;
 if(!M::intersect(s,{{2LL,2LL,3LL},{3LL,3LL,5LL}},h)||h.blocked)return false;
 if(!M::intersect(s,{{-1LL,-1LL,11LL},{1LL,1LL,12LL}},h)||h.blocked)return false;
 if(!M::reflect(4LL,1LL,r)||r.direct.x!=15LL||r.direct.y!=8LL||r.shadow.x!=15LL||r.shadow.y!=-8LL||r.magnitude!=17LL)return false;
 return !M::reflect(-9223372036854775807LL-1LL,1LL,r)&&r.magnitude==17LL;
}
static_assert(geometry());
bool rays() noexcept {
 R::Request in{};R::Witness w{};
 in.sun_source=99ULL;in.plant_source=1ULL;in.p=7ULL;in.stride=5ULL;in.count=5ULL;
 in.sun={0LL,0LL,10LL};in.target={0LL,0LL,0LL};in.spacing=1LL;
 if(!R::evaluate(in,w)||w.visible!=5ULL||w.blocked||w.denominator!=5ULL)return false;
 in.occluder_count=1ULL;in.occluders[0]={2ULL,{{-20LL,-1LL,3LL},{20LL,1LL,5LL}}};
 if(!R::evaluate(in,w)||w.visible||w.blocked!=5ULL||w.rays[0].first_blocker!=2ULL)return false;
 in.occluders[0]={2ULL,{{-1LL,-1LL,3LL},{1LL,1LL,5LL}}};
 if(!R::evaluate(in,w)||w.visible!=4ULL||w.blocked!=1ULL)return false;
 in.occluders[0].source=1ULL;
 return !R::evaluate(in,w)&&w.visible==4ULL;
}
bool garden() noexcept {
 E::Request in{};E::Witness w{};
 in.sun_source=99ULL;in.sun={0LL,-100LL,300LL};
 W top=0LL;
 for(U t=0ULL;t<=30ULL;++t){
  in.seconds=t;
  if(!E::evaluate(in,w)||w.total_rays!=30ULL||w.visible_rays>w.total_rays||
    w.grove.growth.numerator!=t*E::L::SECOND)return false;
  if(t==0ULL)top=w.bounds[0].high.z;
  if(t==30ULL&&w.bounds[0].high.z<=top)return false;
  for(U i=0ULL;i<6ULL;++i)if(w.light[i].source.target.z!=w.bounds[i].high.z||
   w.light[i].rays_cast!=5ULL||w.light[i].visible+w.light[i].blocked!=5ULL)return false;
 }
 in.femtoseconds=E::L::SECOND;
 return !E::evaluate(in,w)&&w.grove.growth.numerator==E::L::DURATION;
}
}
int main(){if(!patterns())return 1;if(!geometry())return 2;if(!rays())return 3;if(!garden())return 4;return 0;}
