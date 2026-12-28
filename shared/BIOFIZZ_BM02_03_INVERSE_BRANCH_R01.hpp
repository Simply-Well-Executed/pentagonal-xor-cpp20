/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::BM02_03_INVERSE_BRANCH_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8&&~0ULL==0xffffffffffffffffULL);
inline constexpr W LIMIT=1000000LL;
struct Ratio { W numerator{},denominator{}; };
enum class Status:W { invalid_domain,no_solution,solution_candidate };
struct Witness {
 Ratio source{};
 W discriminant_numerator{}; // sqrt((4*d-n)/d), never evaluated
 U left{},right{}; // disjoint angular arc ownership masks
 W count{};
 Status status{Status::invalid_domain};
};
constexpr bool admitted(Ratio r) noexcept {
 return r.denominator>=1LL&&r.denominator<=LIMIT&&
 r.numerator>=-LIMIT&&r.numerator<=LIMIT;
}
constexpr W count(U m) noexcept {
 W n=0LL;for(W i=0LL;i<6LL;++i)if(m&(1ULL<<static_cast<U>(i)))++n;return n;
}
// Angular arcs are half-open, left endpoint owned. No floating point or inverse trig.
constexpr Witness solve(Ratio r) noexcept {
 Witness w{};w.source=r;
 if(!admitted(r))return w;
 const W n=r.numerator,d=r.denominator;
 w.discriminant_numerator=4LL*d-n;
 if(n < -5LL*d||n>4LL*d){w.status=Status::no_solution;return w;}
 if(n==-5LL*d)w.left=32ULL;             // 3pi/2, arc 5
 else if(n<3LL*d)w.left=48ULL;          // negative sine, arcs 4 and 5
 else if(n==3LL*d){w.left=17ULL;w.right=4ULL;} // zero and +1
 else if(n<4LL*d){w.left=9ULL;w.right=6ULL;}   // below/above sin=1/2
 else w.left=10ULL;                    // vertex counted once; arcs 1 and 3
 w.count=count(w.left|w.right);
 w.status=Status::solution_candidate;return w;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
