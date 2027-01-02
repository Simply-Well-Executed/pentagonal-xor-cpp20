/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_SVINGVINE_TEXT_DELAY.hpp"
namespace S=GLONASS::BIOFIZZ::FLEC_R09::SVINGVINE_TEXT;
namespace D=GLONASS::BIOFIZZ::FLEC_R09::FRACTIONAL_DELAY_CANDIDATE;
int main(){
 if(!S::fixture()||!D::fixture())return 1;
 S::A::MODEL m{};if(!S::M::select(S::A::fixture_model(),m))return 2;
 constexpr unsigned rates[]={44100,48000,96000};
 constexpr D::L values[]={-32768,-19616,0,19616,32767};
 constexpr D::U fractions[3][3]={{717200000,216000000,432000000},{523690000,563200000,126400000},{916170000,17600000,35200000}};
 constexpr D::U whole[3][3]={{559,609,1218},{848,923,1847},{2307,2512,5024}};
 unsigned cases=0;
 for(unsigned h=0;h<3;++h)for(unsigned r=0;r<3;++r)for(auto x:values)for(auto y:values){
  D::WITNESS w{};
  if(!D::sample(m,h,rates[r],{10000,x},{9999,y},w)||
     w.fraction!=fractions[h][r]||w.output_index!=10000+whole[h][r])return 3;
  // Independent integer oracle: compare distance to adjacent integers.
  const D::L n=x*D::DEN+(y-x)*static_cast<D::L>(fractions[h][r]);
  const D::L k=n/D::DEN;
  const D::L rem=n%D::DEN;
  const D::L other=k+(rem<0?-1:1);
  const D::L d0=rem<0?-rem:rem;
  const D::L d1=D::DEN-d0;
  const D::L expected=d0<d1?k:d1<d0?other:k%2?k:other;
  if(w.numerator!=n||w.rounded!=expected)return 4;
  ++cases;
 }
 return cases==225?0:5;
}
