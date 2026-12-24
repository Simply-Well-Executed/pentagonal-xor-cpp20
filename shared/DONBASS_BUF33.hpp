// SPDX-License-Identifier: 0BSD
#pragma once
// Additive DONBASS family exact numerical projection; no historical type alias.
// JEWLAS^4 and LONGAS are local mathematical labels, not SLIDING wire types.
namespace SWE::DONBASS::BUF33 {
using I=long long;
using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8);
struct JEWLA { I numerator{}; U denominator{1}; };
struct ZXY { I z{},x{},y{}; };
struct Vec9aProjection { ZXY input{},hypothetical{}; };
struct And3y { JEWLA z{},x{},y{}; };
enum Column:unsigned { COORDINATE, JEWLAS4, COUSIN };
struct Buf33 {
 Vec9aProjection source{};
 JEWLA cell[3][3]{};
 JEWLA Pwhole{}; // separable quartic total
 JEWLA quadratic{}; // original regularized cousin's quadratic magnitude
 And3y cousin{};
};
constexpr bool bounded(I n,I bound) noexcept {
 return n>=-bound&&n<=bound;
}
constexpr bool valid(ZXY p) noexcept {
 return bounded(p.z,1000000)&&bounded(p.x,1000000)&&bounded(p.y,1000000);
}
// Source operands retain original bound; summed numerators must fit this
// conservative quartic domain. 3*40000^4 = 7680000000000000000 < INT64_MAX.
constexpr bool construct(Vec9aProjection src,Buf33& out) noexcept {
 if(!valid(src.input)||!valid(src.hypothetical))return false;
 const I a[3]={src.input.z+src.hypothetical.z,
               src.input.x+src.hypothetical.x,
               src.input.y+src.hypothetical.y};
 I q=0,p=0;
 for(I n:a){
  if(!bounded(n,40000))return false;
  const I n2=n*n;
  q+=n2;p+=n2*n2;
 }
 Buf33 b{};b.source=src;
 b.Pwhole={p,16};b.quadratic={q,4};
 // Preserve the existing DONBASS cousin law v/(1+quadratic).
 // Quartic Pwhole does not redefine that law.
 for(unsigned i=0;i<3;++i){
  const I n=a[i],n2=n*n;
  b.cell[i][COORDINATE]={n,2};
  b.cell[i][JEWLAS4]={n2*n2,16};
  b.cell[i][COUSIN]={2*n,static_cast<U>(q+4)};
 }
 b.cousin={b.cell[0][COUSIN],b.cell[1][COUSIN],b.cell[2][COUSIN]};
 out=b;return true;
}
inline constexpr bool FASTPI_DEFINED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
