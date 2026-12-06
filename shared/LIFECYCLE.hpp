/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "HEREAO.hpp"
namespace swe::cosmics::lifecycle {
using Phase=hereao::Phase;
inline constexpr unsigned PRODUCTION=1, PROPAGATION=2, INTERACTION=4, TRANSFORMATION=8, CONSERVATION=16;
struct Mask {unsigned expected,observed;};
constexpr bool valid(unsigned m) noexcept {return (m&~31u)==0u;}
constexpr bool conforms(Mask m) noexcept {
 return valid(m.expected)&&valid(m.observed)&&(m.expected&CONSERVATION)!=0u&&(m.expected^m.observed)==0u;
}
// Synthetic binding only; no authentication or host release proof.
constexpr bool gate(Mask head,Mask tail,Phase p,bool binding_verified) noexcept {
 return conforms(head)&&conforms(tail)&&head.expected==tail.expected&&p==Phase::terminated&&binding_verified;
}
static_assert(gate({31,31},{31,31},Phase::terminated,true));
static_assert(!gate({31,31},{31,15},Phase::terminated,true));
}
