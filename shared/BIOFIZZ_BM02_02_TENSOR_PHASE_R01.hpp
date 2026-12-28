/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Restricted exact pure-state mathematical LAB; no physical or production claim.
namespace SWE::BIOFIZZ::BM02_02_TENSOR_PHASE_R01 {
using W=long long;
static_assert(sizeof(W)==8);
struct Q { W a{},b{}; }; // a+b*sqrt(2)
struct C { Q re{},im{}; };
struct Input { W denominator{}; C z[4]{}; }; // amplitudes z/sqrt(D), basis 00,01,10,11
struct Witness { Input source{}; C joint[4][4]{}; Q det_squared{},xx{},xy{}; bool separable{}; };
enum class Status:W { outside_domain, not_normalized, candidate_only };
namespace detail {
// All helpers used only on admitted bounded inputs/intermediates.
constexpr Q add(Q x,Q y) noexcept {return {x.a+y.a,x.b+y.b};}
constexpr Q sub(Q x,Q y) noexcept {return {x.a-y.a,x.b-y.b};}
constexpr Q mul(Q x,Q y) noexcept {return {x.a*y.a+2LL*x.b*y.b,x.a*y.b+x.b*y.a};}
constexpr C sub(C x,C y) noexcept {return {sub(x.re,y.re),sub(x.im,y.im)};}
constexpr C conj(C x) noexcept {return {x.re,{-x.im.a,-x.im.b}};}
constexpr C mul(C x,C y) noexcept {return {sub(mul(x.re,y.re),mul(x.im,y.im)),add(mul(x.re,y.im),mul(x.im,y.re))};}
constexpr Q norm(C x) noexcept {return add(mul(x.re,x.re),mul(x.im,x.im));}
constexpr bool bounded(Q x) noexcept {return x.a>=-2LL&&x.a<=2LL&&x.b>=-2LL&&x.b<=2LL;}
}
constexpr bool same(Q x,Q y) noexcept {return x.a==y.a&&x.b==y.b;}
constexpr bool same(C x,C y) noexcept {return same(x.re,y.re)&&same(x.im,y.im);}
constexpr bool same(const Input& x,const Input& y) noexcept {
 if(x.denominator!=y.denominator)return false;
 for(W i=0LL;i<4LL;++i)if(!same(x.z[i],y.z[i]))return false;
 return true;
}
constexpr bool same(const Witness& x,const Witness& y) noexcept {
 if(!same(x.source,y.source)||!same(x.det_squared,y.det_squared)||!same(x.xx,y.xx)||
    !same(x.xy,y.xy)||x.separable!=y.separable)return false;
 for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)if(!same(x.joint[i][j],y.joint[i][j]))return false;
 return true;
}
constexpr Status evaluate(const Input& in,Witness& out) noexcept {
 if(in.denominator<1LL||in.denominator>96LL)return Status::outside_domain;
 for(W i=0LL;i<4LL;++i)if(!detail::bounded(in.z[i].re)||!detail::bounded(in.z[i].im))return Status::outside_domain;
 Q total{};
 for(W i=0LL;i<4LL;++i)total=detail::add(total,detail::norm(in.z[i]));
 if(!same(total,Q{in.denominator,0LL}))return Status::not_normalized;
 Witness next{};next.source=in;
 for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)next.joint[i][j]=detail::mul(in.z[i],detail::conj(in.z[j]));
 const C det=detail::sub(detail::mul(in.z[0],in.z[3]),detail::mul(in.z[1],in.z[2]));
 next.det_squared=detail::norm(det);next.separable=same(det,C{});
 // joint, XX, XY numerators share D; |det(amplitude matrix)|^2 uses D^2.
 const Q xr=detail::add(next.joint[0][3].re,next.joint[1][2].re);
 const Q yi=detail::sub(next.joint[1][2].im,next.joint[0][3].im);
 next.xx=detail::add(xr,xr);next.xy=detail::add(yi,yi);
 out=next;return Status::candidate_only;
}
// Exact equality to external source, not authentication or independent oracle.
constexpr bool verify(const Input& expected,const Witness& observed) noexcept {
 Witness fresh{};
 return evaluate(expected,fresh)==Status::candidate_only&&same(fresh,observed);
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
