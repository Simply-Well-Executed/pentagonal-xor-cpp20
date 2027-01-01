/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_DREAM_WINKLE.hpp"
namespace PRINTEXAS::WINKLE_DIMPLE {
using U64=unsigned long long;using I64=long long;
enum class FORM:unsigned char{WINKLE,DIMPLE};
struct PROFILE{FORM form{};I64 displacement{};U64 radius{};};
inline constexpr PROFILE QQ[]{{FORM::WINKLE,360,300},{FORM::DIMPLE,-180,300},{FORM::WINKLE,360,300}};
// GLONASS-071 last observed UI setting; separate from the authored baseline.
inline constexpr PROFILE OBSERVED_UI[]{{FORM::WINKLE,60,300},{FORM::DIMPLE,-180,300},{FORM::WINKLE,60,300}};
struct TIP{unsigned profile{};U64 observation_receipt{},calibration_receipt{};};
inline constexpr unsigned OUTPUT_TIPS[]{0,2};
constexpr bool VALID(PROFILE p)noexcept{return p.radius&&((p.form==FORM::WINKLE&&p.displacement>0)||(p.form==FORM::DIMPLE&&p.displacement<0));}
constexpr bool TIP_PROFILE(unsigned i)noexcept{return i==0||i==2;}
static_assert(VALID(QQ[0])&&VALID(QQ[1])&&VALID(QQ[2])&&!TIP_PROFILE(1));
inline constexpr bool GEOMETRY_ESTABLISHES_PSI=false,HARDWARE_ACTUATION_IMPLEMENTED=false;
}
