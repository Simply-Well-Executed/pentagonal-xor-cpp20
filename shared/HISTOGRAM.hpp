/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe::cosmics::biomeasure {
struct Histogram {unsigned bins[6]{};unsigned total{};};
struct Ratio {unsigned numerator,denominator;};
enum class Verdict : unsigned char {unknown,no,yes};
constexpr Histogram build() noexcept {
 Histogram h{};
 for(unsigned a=0;a<32;++a)for(unsigned b=0;b<32;++b){
 unsigned x=a^b,k=0;for(;x;x>>=1)k+=x&1u;
 ++h.bins[k];++h.total;
 }return h;
}
inline constexpr auto exact=build();
constexpr Ratio normalized(unsigned k) noexcept {return k<6?Ratio{exact.bins[k],exact.total}:Ratio{0,0};}
constexpr Verdict normal(unsigned k,unsigned lo,unsigned hi) noexcept {
 if(k>=6||lo>hi||hi>=6)return Verdict::unknown;
 return k>=lo&&k<=hi?Verdict::yes:Verdict::no;
}
constexpr Verdict usual(unsigned k) noexcept {
 if(k>=6)return Verdict::unknown;
 for(unsigned i=0;i<6;++i)if(exact.bins[i]>exact.bins[k])return Verdict::no;
 return Verdict::yes;
}
constexpr Verdict suspect(unsigned k,unsigned threshold) noexcept {
 if(k>=6||threshold>1024)return Verdict::unknown;
 return exact.bins[k]<threshold?Verdict::yes:Verdict::no;
}
static_assert(exact.total==1024&&exact.bins[0]==32&&exact.bins[1]==160&&exact.bins[2]==320&&exact.bins[3]==320&&exact.bins[4]==160&&exact.bins[5]==32);
}
