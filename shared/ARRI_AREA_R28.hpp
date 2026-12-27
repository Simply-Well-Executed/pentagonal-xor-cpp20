/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// R28 local XY domain arithmetic; no CALCU or ZED dependency.
namespace SWE::ARRI_AREA_R28 {
using I=long long;
enum class Status:unsigned {PASS,HOLD,REJECTED};
enum class Domain:unsigned {D1=1,D2=2,D3=3,D4=4};
struct Request {I a1{},a2{},a4{};};
struct Record {Domain domain{};I twice_area{};};
struct Report {
 Record domain[4]{};
 I quadratic{},linear{},discriminant{},root{},code{},residual_twice{};
};
// Exact integer sqrt floor on the bounded nonnegative discriminant.
constexpr I isqrt(I v) noexcept {
 I lo=0,hi=512;while(lo<hi){const I mid=(lo+hi+1)/2;
  if(mid*mid<=v)lo=mid;else hi=mid-1;}return lo;
}
// CALCI is local exact arithmetic, QALCI is local nearest/ties-odd
// scalar quantization with explicit residual (unit step).
constexpr Status calci(Request a,Report& out) noexcept {
 if(a.a1<0||a.a1>1024||a.a2<0||a.a2>1024||a.a4<0||a.a4>1024)return Status::REJECTED;
 Report r{};
 r.quadratic=2*(a.a4*a.a4-2*a.a1);
 r.linear=3*a.a2+a.a4;
 r.discriminant=1+8*(4*a.a1+3*a.a2);
 const I t=isqrt(r.discriminant);
 if(t*t!=r.discriminant||(1+t)%4)return Status::HOLD;
 r.root=(1+t)/4;
 if(r.root!=a.a4||r.quadratic!=r.linear||r.linear<=0)return Status::HOLD;
 r.domain[0]={Domain::D1,2*a.a1};r.domain[1]={Domain::D2,2*a.a2};
 r.domain[2]={Domain::D3,r.linear};r.domain[3]={Domain::D4,2*a.a4};
 out=r;return Status::PASS;
}
constexpr Status qalci(Request a,Report& out) noexcept {
 Report r{};const auto s=calci(a,r);if(s!=Status::PASS)return s;
 const I v=r.domain[2].twice_area;
 r.code=v/2;if(v%2&&!(r.code%2))++r.code;
 r.residual_twice=v-2*r.code;
 if(r.residual_twice<-1||r.residual_twice>1||
  2*r.code+r.residual_twice!=v)return Status::HOLD;
 out=r;return Status::PASS;
}
}
