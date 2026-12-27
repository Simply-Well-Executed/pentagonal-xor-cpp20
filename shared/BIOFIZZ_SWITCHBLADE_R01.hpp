/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TYEAR_R39.hpp"
namespace GLONASS::BIOFIZZ::SWITCHBLADE_R01 {
namespace D=TYEAR_R39;
using Context=D::Context;using Receipt=D::Receipt;using Status=D::Status;
using Reason=D::Reason;using Ratio=D::Ratio;using Op=D::Op;
// Prospective names only. Frozen R39-R40 and PIKINGSTAR R01-R08
// identifiers, enum values, CROWN labels and historical evidence stay intact.
inline constexpr D::Policy AUTO=D::Policy::AUTO;
inline constexpr D::Policy INDUCE_SWITCHBLADE=D::Policy::INDUCE_JIE;
inline constexpr D::Route DAGGER=D::Route::DAGGER;
inline constexpr D::Route SWITCHBLADE_WIDE=D::Route::JIE_WIDE;
static_assert(static_cast<unsigned>(INDUCE_SWITCHBLADE)==1);
static_assert(static_cast<unsigned>(SWITCHBLADE_WIDE)==2);
inline constexpr const char* route_name(D::Route r) noexcept {
 return r==DAGGER?"DAGGER":r==SWITCHBLADE_WIDE?"SWITCHBLADE_WIDE":"UNROUTED";
}
constexpr Status SWITCHBLADE(Context c,Op op,Reason reason) noexcept {
 return D::jie(c,op,reason);
}
constexpr Status eval(Context c,Op op,Ratio a,Ratio b,Ratio& out,Receipt& receipt) noexcept {
 return D::eval(c,op,a,b,out,receipt);
}
template<unsigned N> constexpr Status eval(Context c,Op op,const D::R::RATIONAL<N>& a,
 const D::R::RATIONAL<N>& b,D::R::RATIONAL<N>& out,Receipt& receipt) noexcept {
 return D::eval(c,op,a,b,out,receipt);
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
