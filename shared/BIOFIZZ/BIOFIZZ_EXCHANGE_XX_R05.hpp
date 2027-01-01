/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_EXCHANGE_R05.hpp"
#include "BIOFIZZ_PROGRESSIVE_XX_R04.hpp"
namespace GLONASS::BIOFIZZ::EXCHANGE_XX_R05 {
namespace E=::GLONASS::FLOMOTION_EXCHANGE_R05;
namespace B=PROGRESSIVE_XX_R04;
using Status=E::Status;
struct Preview {E::Report exchange{};B::Preview prior{};};
// No inferred relation between thermal, geometric, raster or permutation
// inputs. Independently recompute the source witnesses before staging.
constexpr Status preview(const E::Input& input,const B::X::Request& request,
 const B::R::ZCLINE::Frame& a,const B::R::ZCLINE::Frame& b,B::R::PiPiPi::Layout layout,
 E::U x,E::U y,const B::B::G::Box& before,const B::B::G::Box& after,Preview& out) noexcept {
 Preview z{};const auto s=E::evaluate(input,z.exchange);if(s!=Status::PASS)return s;
 if(!E::verify_exchanges(input,{z.exchange.permanent,z.exchange.determinant}))return Status::HOLD;
 const auto t=B::preview(request,a,b,layout,x,y,before,after,z.prior);if(t!=Status::PASS)return t;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
