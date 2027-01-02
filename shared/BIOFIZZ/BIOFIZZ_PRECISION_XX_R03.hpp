/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_HYPERNOVA_R03.hpp"
#include "BIOFIZZ_FLOMOTION_XX_R02.hpp"
namespace GLONASS::BIOFIZZ::PRECISION_XX_R03 {
namespace X=::GLONASS::FLOMOTION_HYPERNOVA_R03;
namespace B=FLOMOTION_XX_R02;
namespace R=::GLONASS::FLOMOTION_R01;
using Status=X::Status;
struct Preview {X::Report instruments{};B::Preview raster{};};
// Recompute the two independent XY reports from caller-provided sources.
// Preview has no publication authority and does not bind thermal energy,
// equilibrium temperature, prism coordinates or raster ownership together.
constexpr Status preview(const X::Request& request,const R::ZCLINE::Frame& a,const R::ZCLINE::Frame& b,
 R::PiPiPi::Layout layout,X::U x,X::U y,const B::G::Box& before,const B::G::Box& after,Preview& out) noexcept {
 Preview z{};const auto s=X::xy_fold(request,z.instruments);if(s!=Status::PASS)return s;
 const auto t=B::preview(a,b,layout,x,y,before,after,z.raster);if(t!=Status::PASS)return t;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
