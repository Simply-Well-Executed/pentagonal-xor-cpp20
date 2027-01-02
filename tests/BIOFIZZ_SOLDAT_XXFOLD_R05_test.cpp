/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_XXFOLD_R05.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace F=GLONASS::BIOFIZZ::SOLDAT_XXFOLD_R05;
constexpr bool fixture(){
 if(F::alphabet[8]!='J'||F::alphabet[9]!='\0')return false;
 auto f=F::expand();if(!F::audit(f)||f.residual[9]!=0)return false;
 f.count[0]++;if(F::audit(f))return false;
 F::Address a{};if(!F::unrank(123456789u,a)||!F::audit(123456789u,a))return false;
 const unsigned expected[9]={2,7,7,2,6,6,7,8,0};
 for(unsigned j=0;j<9;++j)if(a.coordinate[j]!=expected[j])return false;
 auto bad=a;bad.step[0].remainder[0]=9;if(F::audit(123456789u,bad))return false;
 if(F::unrank(F::addresses,a)||!F::audit(123456789u,a))return false;
 if(!F::unrank(0,a)||!F::audit(0,a)||!F::unrank(F::addresses-1,a)||!F::audit(F::addresses-1,a))return false;
 F::Trace trace{};if(!F::build(trace)||!F::audit(trace))return false;
 trace.frame[16].lane[0]=-trace.frame[16].lane[0];return !F::audit(trace);
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 for(unsigned j=0;j<9;++j){
  for(unsigned k=0;k<1024;++k){
   const unsigned r=j*F::powers[8]+k;
   F::Address a{};if(!F::unrank(r,a)||!F::audit(r,a)||a.coordinate[0]!=j)return 2;
  }
 }
 return 0;
}
