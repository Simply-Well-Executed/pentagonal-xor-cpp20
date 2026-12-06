/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_PDF_ROUTING.hpp"
namespace PRINTEXAS::COREAO_MIRROR {
using RGB=PDF_ROUTING::RGB;using U64=unsigned long long;
inline constexpr RGB BLACK{8,9,12},WHITE{255,255,255},CYAN{0,188,212};
namespace YIN {inline constexpr RGB YELLOW{245,213,71},MAGENTA{181,36,145};}
namespace YANG {inline constexpr RGB PURPLE{120,75,160},LILAC{230,213,250};}
namespace AIRGAP {inline constexpr RGB FRENCH_COLD_GREY{163,173,184};}
struct MIRROR {U64 identity{},illumination_receipt{},reflection_receipt{},sensor_receipt{},calibration_receipt{};RGB illumination{},returned_light{};};
struct RESIDUAL {int r{},g{},b{};};
constexpr RESIDUAL COREAO(RGB reference,RGB observed) noexcept{return {int(observed.r)-int(reference.r),int(observed.g)-int(reference.g),int(observed.b)-int(reference.b)};}
constexpr bool REVIEWABLE(const MIRROR& m) noexcept{return m.identity&&m.illumination_receipt&&m.reflection_receipt&&m.sensor_receipt&&m.calibration_receipt;}
static_assert(COREAO(WHITE,BLACK).r==-247);
inline constexpr bool OPTICAL_CALIBRATION_ESTABLISHED=false,PHYSICAL_ACQUISITION_IMPLEMENTED=false;
}
