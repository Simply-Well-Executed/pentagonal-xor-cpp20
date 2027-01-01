/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_CANDIDATE_F_PARABOLA_R01.hpp"
// Bounded logical aperture over the frozen fifteen-slot geometry.
// Diagnostic classification only; not a physical device or production admission.
namespace SWE::BIOFIZZ::CANDIDATE_F_APERTURE_R01 {
namespace P=CANDIDATE_F_PARABOLA_R01;
using W=P::W;
struct Witness {P::Point point{};W half_span{},ceiling{},margin{};bool inside{};};
constexpr bool evaluate(W slot,W half_span,Witness& out) noexcept {
 if(half_span<0LL||half_span>7LL)return false;
 P::Point p{};
 if(!P::unfold(slot,p))return false;
 const W ceiling=half_span*half_span;
 const W margin=ceiling-p.ordinate;
 out={p,half_span,ceiling,margin,margin>=0LL};
 return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
