/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// CPU-only, additive exact SHUNT projection. No alias to historical geometry.
namespace SWE::BIOFIZZ::NORP_SHUNT_TENSOR_R01 {
using U=unsigned long long;
using I=long long;
static_assert(sizeof(U)==8&&sizeof(I)==8&&~U{0}==0xFFFFFFFFFFFFFFFFULL);
inline constexpr U AXES=3ULL,LANES=9ULL;
enum class Status {candidate_only,short_missing,reject_range};
enum class Axis:U {Z=0ULL,X=1ULL,Y=2ULL};
// C++ identifiers cannot start with a digit: Cousin6ndy is the local 6ndy adapter.
// Inputs are already decoded signed digit values, not ASCII BIN tokens.
struct Cousin6ndy {
 U source{}; I axis[AXES]{};
 constexpr bool operator==(const Cousin6ndy&)const noexcept=default;
};
struct Buf33 {
 U source{}; I cell[AXES][AXES]{};
 constexpr bool operator==(const Buf33&)const noexcept=default;
};
struct Vec9a {
 U lane[LANES]{};
 constexpr bool operator==(const Vec9a&)const noexcept=default;
};
struct Tensor {
 Cousin6ndy a{}; Buf33 b{};
 Vec9a X{},Q{},S{}; // three 3x3 planes, index 3*r+c
 constexpr bool operator==(const Tensor&)const noexcept=default;
};
namespace detail {
constexpr bool digit(I v) noexcept {return v>=0LL&&v<=9LL;}
// Private bounded helper: u+v<=27, no carry-out above bit 4.
constexpr U carry5(U u,U v) noexcept {
 U c=0ULL,k=0ULL;
 for(U i=0ULL;i<5ULL;++i){
  const U x=(u>>i)&1ULL,y=(v>>i)&1ULL;
  k^=c<<i;c=(x&y)^((x^y)&c);
 }
 return k;
}
}
constexpr Status evaluate(const Cousin6ndy& a,const Buf33& b,Tensor& out) noexcept {
 if(!a.source||!b.source)return Status::short_missing;
 for(U r=0ULL;r<AXES;++r){
  if(!detail::digit(a.axis[r]))return Status::reject_range;
  for(U c=0ULL;c<AXES;++c)
   if(!detail::digit(b.cell[r][c]))return Status::reject_range;
 }
 Tensor t{};t.a=a;t.b=b;
 for(U r=0ULL;r<AXES;++r)for(U c=0ULL;c<AXES;++c){
  const U u=static_cast<U>(a.axis[r]),v=static_cast<U>(b.cell[r][c]);
  const U k=AXES*r+c;
  t.X.lane[k]=(3ULL*u)^(3ULL*v);
  t.Q.lane[k]=((u^v)<<1ULL)^detail::carry5(u,2ULL*u)
    ^detail::carry5(v,2ULL*v)^detail::carry5(u,v);
  t.S.lane[k]=t.X.lane[k]^t.Q.lane[k];
 }
 out=t;return Status::candidate_only;
}
// Route obligation only; no grounding event, receipt consumption or publication.
constexpr bool requires_grounding(Status s) noexcept {return s==Status::short_missing;}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
