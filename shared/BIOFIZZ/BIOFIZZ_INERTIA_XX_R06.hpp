/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_INERTIA_R06.hpp"
#include "BIOFIZZ_EXCHANGE_XX_R05.hpp"
namespace GLONASS::BIOFIZZ::INERTIA_XX_R06 {
namespace N=::GLONASS::FLOMOTION_INERTIA_R06;
namespace B=EXCHANGE_XX_R05;
namespace R=B::B::R;
namespace X=B::B::X;
namespace Geometry=ENGINE2D3D_R01;
using Status=N::Status;
// Four triangular sides and one quadrilateral base. Conceptual unbounded
// mathematical scope is not a numeric area, dimension or allocation.
enum class Face:unsigned {CHANGE,GEOMETRY,ENERGY,SYMMETRY,INERTIA};
inline constexpr Face side[4]={Face::CHANGE,Face::GEOMETRY,Face::ENERGY,Face::SYMMETRY};
inline constexpr Face base=Face::INERTIA;
struct Preview {B::Preview prior{};N::Report inertia{};};
// Separate receiving witness. No automatic binding to thermal, exchange,
// raster or prism inputs; no actuator, simulation clock or publication.
constexpr Status preview(const N::Input& inertia,const B::E::Input& exchange,const X::Request& request,
 const R::ZCLINE::Frame& a,const R::ZCLINE::Frame& b,R::PiPiPi::Layout layout,
 N::U x,N::U y,const Geometry::Box& before,const Geometry::Box& after,Preview& out) noexcept {
 Preview z{};
 const auto s=N::evaluate(inertia,z.inertia);if(s!=Status::PASS)return s;
 const auto t=B::preview(exchange,request,a,b,layout,x,y,before,after,z.prior);
 if(t!=Status::PASS)return t;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
