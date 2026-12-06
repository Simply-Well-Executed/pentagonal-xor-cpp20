/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe::cosmics::bardiche {
enum class Witness : unsigned char {unknown,contradiction,conformant};
enum class Verdict : unsigned char {incomplete,review,conformant};
struct Counts {unsigned t,c,u;};
template<unsigned N> struct BARDICHE {
 static_assert(N>0&&N<=99999);
 Witness blade[N]{};
 constexpr Counts scan() const noexcept {
 Counts r{};
 for(unsigned i=0;i<N;++i)switch(blade[i]){
 case Witness::conformant:++r.t;break;
 case Witness::contradiction:++r.c;break;
 default:++r.u;break;
 }return r;
 }
 constexpr Verdict qualify() const noexcept {
 const auto r=scan();return r.c?Verdict::review:r.u?Verdict::incomplete:Verdict::conformant;
 }
};
// Historical project names denote synthetic evidence checks, not human lie detection.
using TRUTH9=BARDICHE<9>;
using LIEDETECTOR99999=BARDICHE<99999>;
}
