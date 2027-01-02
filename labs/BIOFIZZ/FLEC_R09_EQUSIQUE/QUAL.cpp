/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_EQUSIQUE.hpp"
namespace E=GLONASS::BIOFIZZ::FLEC_R09::EQUSIQUE;
using E::U;using E::L;
int main(){
 const auto f=E::fixture_fusion();
 constexpr unsigned rates[3]={44100,48000,96000};
 constexpr U whole[3][3]={{559,609,1218},{848,923,1847},{2307,2512,5024}};
 constexpr U frac[3][3]={{717200000,216000000,432000000},{523690000,563200000,126400000},{916170000,17600000,35200000}};
 constexpr U near[3][3]={{560,609,1218},{849,924,1847},{2308,2512,5024}};
 constexpr unsigned pitches[4]={110,220,440,880};
 unsigned clocks=0,phase_cases=0,masks=0,bindings=0,pcm=0;
 for(unsigned i=0;i<3;++i){
  const auto style=static_cast<E::STYLE>(i);
  for(unsigned j=0;j<3;++j){
   E::CLOCK w{};
   if(!E::clock(style,rates[j],12,w)||w.floor_samples!=whole[i][j]||
      w.fraction!=frac[i][j]||w.nearest_samples!=near[i][j]||
      w.scheduled_floor!=12+whole[i][j]||w.scheduled_nearest!=12+near[i][j])return 1;
   ++clocks;
  }
  for(unsigned hz:pitches)for(unsigned m=0;m<3;++m){
   E::PHASE w{};
   if(!E::phase(style,static_cast<E::MARK>(m),hz,w)||
      w.natural>=E::TURN||w.target>=E::TURN||w.additional>=E::TURN||
      (w.natural+w.additional)%E::TURN!=w.target)return 2;
   // Independent cycle remainder before multiplication by 360.
   if(w.natural!=((U(hz)*E::DELAY_NS[i])%E::BILLION)*360)return 3;
   ++phase_cases;
  }
  for(unsigned mask=0;mask<32;++mask){
   auto b=f;b.head[i].observed=mask;
   if(E::ready(b)!=(mask==31))return 4;
   ++masks;
  }
  for(L x=-32768;x<=32767;++x){
   E::WITNESS w{};
   if(!E::bond(f,style,96000,880,123,x,w)||w.head_identity!=f.head[i].identity||
      w.kilohm_identity!=f.kilohm_identity||w.pcm.reconstructed!=x||
      !E::T::same(w.pcm.direct,w.pcm.restored))return 5;
   ++pcm;
  }
 }
 for(unsigned a=0;a<3;++a)for(unsigned b=0;b<3;++b)for(unsigned c=0;c<3;++c){
  auto v=f;v.head[0].mark=static_cast<E::MARK>(a);v.head[1].mark=static_cast<E::MARK>(b);v.head[2].mark=static_cast<E::MARK>(c);
  if(E::ready(v)!=(a!=b&&a!=c&&b!=c))return 6;
  ++bindings;
 }
 auto bad=f;bad.head[1].identity=bad.head[0].identity;if(E::ready(bad))return 7;
 bad=f;bad.head[1].identity=bad.kilohm_identity;if(E::ready(bad))return 8;
 bad=f;bad.resistance_ohm=999;if(E::ready(bad))return 9;
 bad=f;bad.head[2].soundstar.resistance_ohm=999;if(E::ready(bad))return 10;
 U angle=0;
 if(E::decimal_phase({45,2},angle)||E::decimal_phase({35746,2},angle)||E::decimal_phase({36045,2},angle))return 11;
 E::CLOCK w{};if(E::clock(E::STYLE::FRANCHESICA,0,0,w)||E::clock(E::STYLE::FRANCHESICA,96000,~U(0),w))return 12;
 return clocks==9&&phase_cases==36&&masks==96&&bindings==27&&pcm==196608&&E::fixture()&&E::RELEASE_HOLD?0:13;
}
