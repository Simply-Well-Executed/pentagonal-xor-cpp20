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
#include "../shared/BIOFIZZ/BIOFIZZ_ENGINE2D3D_PHOTOSYNTHESIS_R01.hpp"
namespace {
namespace E=GLONASS::BIOFIZZ::ENGINE2D3D_PHOTOSYNTHESIS_R01;
namespace P=E::P;namespace M=E::M;using U=M::U;
constexpr bool math() noexcept {
 M::Witness w{};
 M::Input r{{0LL,0LL,0LL},{0LL,0LL,10LL},M::Normal::pos_z,5ULL,5ULL,{1000ULL,1000ULL,1000ULL,1000ULL},2ULL};
 constexpr U values[]={0ULL,250ULL,500ULL,750ULL,1000ULL};
 for(U l:values)for(U c:values)for(U a:values)for(U b:values)for(U v=0ULL;v<=5ULL;++v){
  r.resources={l,c,a,b};r.visible=v;
  if(!M::evaluate(r,w))return false;
  const U n=l*b*v,d=5000000ULL;
  const U cap=c<a?c:a;
  const bool limited=n*1000ULL>cap*d;
  const U en=limited?cap:n,ed=limited?1000ULL:d;
  if(w.rate.n*ed!=en*w.rate.d||w.dose.n!=2ULL*w.rate.n||
   w.dose.d!=w.rate.d||w.rate_permille>1000ULL)return false;
 }
 r.resources={1000ULL,1000ULL,1000ULL,1000ULL};r.visible=5ULL;
 for(U k=0ULL;k<6ULL;++k){r.normal=static_cast<M::Normal>(k);
  if(!M::evaluate(r,w)||w.rate_permille!=(k==4ULL?1000ULL:0ULL))return false;}
 r.normal=M::Normal::pos_z;r.sun={3LL,0LL,4LL};
 if(!M::evaluate(r,w)||w.rate_permille!=571ULL||w.view.distance_squared!=25LL)return false;
 r.visible=6ULL;if(M::evaluate(r,w)||w.rate_permille!=571ULL)return false;
 r.visible=5ULL;r.sun=r.plant;if(M::evaluate(r,w)||w.rate_permille!=571ULL)return false;
 M::Perspective p{};
 return M::perspective({-4096LL,-4096LL,-4096LL},{4096LL,4096LL,4096LL},p)&&
 p.manhattan==24576LL&&p.distance_squared==201326592LL;
}
bool garden() noexcept {
 E::Request r{};E::Witness w{};
 r.garden.sun_source=99ULL;r.garden.sun={0LL,-100LL,300LL};
 r.listener={0LL,-64LL,32LL};r.step_seconds=1ULL;r.sample_index=109ULL;
 r.garden.building_count=1ULL;r.garden.buildings[0]={100ULL,{{100LL,100LL,0LL},{110LL,110LL,20LL}}};
 for(U i=0ULL;i<6ULL;++i)r.resources[i]={1000ULL,1000ULL,1000ULL,1000ULL};
 for(U age=0ULL;age<=30ULL;++age){
  r.garden.seconds=age;r.sonification=true;
  if(!E::evaluate(r,w)||w.count!=8ULL||w.mix.schedule.voices!=8ULL||
    w.entity[0].photo_available||w.entity[0].solar.direction_defined||
    w.entity[7].photo_available||w.garden.grove.growth.numerator!=age*E::E::L::SECOND)return false;
  for(U i=1ULL;i<=6ULL;++i)if(!w.entity[i].photo_available||
    w.entity[i].source.entity.source!=w.garden.grove.plants[i-1ULL].id||
    w.entity[i].photo.source.visible!=w.garden.light[i-1ULL].visible)return false;
 }
 r.sonification=false;
 if(!E::evaluate(r,w)||w.mix.schedule.voices||w.mix.x_pcm||w.mix.y_pcm||w.count!=8ULL)return false;
 r.resources[0].water=1001ULL;return !E::evaluate(r,w)&&w.count==8ULL&&!w.source.sonification;
}
}
int main(){volatile U run=1ULL;if(run!=1ULL)return 1;if(!math())return 2;if(!garden())return 3;return 0;}
