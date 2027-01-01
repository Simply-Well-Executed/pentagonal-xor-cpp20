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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_JIG_FREQUENCY_R01.hpp"
namespace {
namespace J=SWE::BIOFIZZ::QUASTAR_JIG_FREQUENCY_R01;
using W=J::W;
constexpr bool controls() noexcept {
 J::Residual r{};
 if(!J::residual({{60000LL,1000LL},1ULL,1ULL},r)||
  r.delta_hz.n!=3000LL||r.delta_hz.d!=1000000LL||r.side!=J::Side::above)return false;
 if(!J::residual({{599969LL,10000LL},1ULL,1ULL},r)||
  r.delta_hz.n!=-1000LL||r.delta_hz.d!=10000000LL||r.side!=J::Side::below)return false;
 if(!J::residual({{59997LL,1000LL},1ULL,1ULL},r)||r.delta_hz.n!=0LL||r.side!=J::Side::at)return false;
 if(J::residual({{1LL,0LL},1ULL,1ULL},r)||r.side!=J::Side::at)return false;
 J::Frequency f{{60LL,1LL},1ULL,1ULL};
 J::Candidate v[3]={{J::Jig::fast,2ULL,9ULL,{{60LL,1LL},5ULL,1ULL}},
  {J::Jig::slow,3ULL,9ULL,{{120LL,2LL},6ULL,1ULL}},
  {J::Jig::standard,4ULL,9ULL,{{60000LL,1000LL},7ULL,1ULL}}};
 J::Consensus c{};
 if(!J::reconcile(f,v,c)||!c.exact_agreement||c.reference.delta_hz.n!=3LL)return false;
 v[1].recovered.hz.n=119LL;
 if(J::reconcile(f,v,c)||c.candidates[1].recovered.hz.n!=120LL)return false;
 v[1].recovered.hz.n=120LL;v[1].source=v[0].source;
 return !J::reconcile(f,v,c)&&c.reference.delta_hz.d==1000LL;
}
static_assert(controls());
}
int main(){
 if(!J::RELEASE_HOLD||J::JIG_INVERSE_IMPLEMENTED||J::BIDI_PIPI_EQUIVALENCE||
 J::WATTAGE_CALIBRATED||J::NATIVE_QUALIFIED||J::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W n=599900LL;n<=600100LL;++n){
  J::Residual r{};
  if(!J::residual({{n,10000LL},1ULL,1ULL},r)||
    r.delta_hz.n!=1000LL*(n-599970LL)||r.delta_hz.d!=10000000LL)return 2;
 }
 return 0;
}
