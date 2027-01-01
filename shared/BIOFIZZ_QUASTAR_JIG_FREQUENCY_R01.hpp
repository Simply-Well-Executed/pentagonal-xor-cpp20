/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::QUASTAR_JIG_FREQUENCY_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr W LIMIT=1000000000LL;
inline constexpr W BASE_N=59997LL,BASE_D=1000LL;
enum class Jig:W { fast=1LL,slow=2LL,standard=3LL };
struct Profile { Jig kind{}; W a{},b{},c{}; };
inline constexpr Profile profiles[3]={{Jig::fast,40LL,32LL,7LL},
 {Jig::slow,40LL,32LL,14LL},{Jig::standard,24LL,32LL,40LL}};
struct Ratio { W n{},d{}; };
struct Frequency { Ratio hz{}; U source{},cycle{}; };
enum class Side:W { below=-1LL,at=0LL,above=1LL };
struct Residual { Frequency original{}; Ratio delta_hz{}; Side side{}; };
constexpr bool valid(Frequency f) noexcept {
 return f.source&&f.cycle&&f.hz.n>=0LL&&f.hz.n<=LIMIT&&
  f.hz.d>=1LL&&f.hz.d<=LIMIT;
}
constexpr bool residual(Frequency f,Residual& out) noexcept {
 if(!valid(f))return false;
 const W n=BASE_D*f.hz.n-BASE_N*f.hz.d;
 out={f,{n,BASE_D*f.hz.d},n<0LL?Side::below:n>0LL?Side::above:Side::at};
 return true;
}
constexpr bool same(Ratio a,Ratio b) noexcept {
 // Internal callers have already checked the input bounds.
 return a.n*b.d==b.n*a.d;
}
// These are supplied candidate inverse results, not an implemented JIG inverse.
// Source IDs identify evidence, not independence or authentication.
struct Candidate { Jig jig{}; U source{},protocol{}; Frequency recovered{}; };
struct Consensus {
 Residual reference{};
 Candidate candidates[3]{};
 bool exact_agreement{};
};
constexpr bool reconcile(Frequency f,const Candidate (&v)[3],Consensus& out) noexcept {
 Consensus r{};
 if(!residual(f,r.reference))return false;
 for(U i=0ULL;i<3ULL;++i){
  const auto& x=v[i];
  if(x.jig!=profiles[i].kind||!x.source||!x.protocol||!valid(x.recovered)||
     x.recovered.cycle!=f.cycle||!same(f.hz,x.recovered.hz))return false;
  for(U j=0ULL;j<i;++j)
   if(x.source==v[j].source||x.recovered.source==v[j].recovered.source)return false;
  r.candidates[i]=x;
 }
 r.exact_agreement=true;out=r;return true;
}
inline constexpr bool JIG_INVERSE_IMPLEMENTED=false,BIDI_PIPI_EQUIVALENCE=false,
 WATTAGE_CALIBRATED=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
