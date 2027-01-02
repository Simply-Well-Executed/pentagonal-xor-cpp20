/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::BM02_04_CUBIC_SEPARATION_R01 {
using W=long long;
static_assert(sizeof(W)==8);
inline constexpr W LIMIT=512LL;
inline constexpr W K_DEN_LIMIT=LIMIT*LIMIT*LIMIT;
struct Ratio { W numerator{},denominator{}; };
// Exact (a+b*sqrt(R))/denominator; R is shared within one witness.
struct Radical { W a{},b{}; };
enum class Status:W { invalid_domain,one_real,repeated,three_distinct };
struct Witness {
 Status status{Status::invalid_domain};
 Ratio beta{},k{},derivative_sum{},discriminant{};
 W radicand{},root_denominator{},derivative_denominator{};
 Radical root[3]{},derivative[3]{},gap[3]{}; // alpha,beta,gamma; beta-alpha,gamma-beta,gamma-alpha
};
constexpr Status classify(Ratio k) noexcept {
 if(k.denominator<1LL||k.denominator>K_DEN_LIMIT||
    k.numerator < -3LL*K_DEN_LIMIT||k.numerator>3LL*K_DEN_LIMIT)return Status::invalid_domain;
 const W twice=2LL*k.denominator;
 if(k.numerator==twice||k.numerator==-twice)return Status::repeated;
 return k.numerator < -twice||k.numerator>twice?Status::one_real:Status::three_distinct;
}
// Parametrize the middle root. Endpoints retained as repeated-root controls.
constexpr Witness separate(Ratio beta) noexcept {
 Witness w{};w.beta=beta;
 const W p=beta.numerator,d=beta.denominator;
 if(d<1LL||d>LIMIT||p < -d||p>d)return w;
 const W d2=d*d,p2=p*p,d3=d2*d,u=d2-p2;
 w.k={p*(3LL*d2-p2),d3};
 w.status=classify(w.k);
 w.radicand=12LL*d2-3LL*p2;
 w.root_denominator=2LL*d;w.derivative_denominator=2LL*d2;
 w.root[0]={-p,-1LL};w.root[1]={2LL*p,0LL};w.root[2]={-p,1LL};
 w.derivative[0]={3LL*(4LL*d2-p2),3LL*p};
 w.derivative[1]={-6LL*u,0LL};
 w.derivative[2]={3LL*(4LL*d2-p2),-3LL*p};
 w.gap[0]={3LL*p,1LL};w.gap[1]={-3LL*p,1LL};w.gap[2]={0LL,2LL};
 // At repeated endpoints sum counts three root slots WITH multiplicity.
 w.derivative_sum={15LL*d2-6LL*p2,d2};
 w.discriminant={27LL*u*u*(4LL*d2-p2),d3*d3};
 return w;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
