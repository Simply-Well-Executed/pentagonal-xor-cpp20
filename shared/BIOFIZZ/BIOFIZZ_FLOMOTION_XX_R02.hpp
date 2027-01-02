/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_R02.hpp"
#include "BIOFIZZ_ENGINE2D3D_R01.hpp"
// No world-to-screen identity, units or publication authority inferred.
namespace GLONASS::BIOFIZZ::FLOMOTION_XX_R02 {
namespace F=::GLONASS::FLOMOTION_R02;
namespace G=ENGINE2D3D_R01;
namespace R=::GLONASS::FLOMOTION_R01;
struct Preview {F::Folded xy{};G::Geometry geometry{};F::Product footprint_increment{};};
constexpr F::Status preview(const R::ZCLINE::Frame& a,const R::ZCLINE::Frame& b,
 R::PiPiPi::Layout l,F::U x,F::U y,const G::Box& old_box,const G::Box& new_box,Preview& out) noexcept {
 Preview w{};
 if(G::geometry(old_box,new_box,w.geometry)!=G::Status::PASS||
    F::product(old_box.extent[0],old_box.extent[1],new_box.extent[0],new_box.extent[1],
    w.footprint_increment)!=F::Status::PASS||
    w.geometry.footprint.change!=w.footprint_increment.delta)return F::Status::REJECTED;
 const auto s=F::xy_fold(a,b,l,x,y,w.xy);
 if(s!=F::Status::PASS)return s;
 out=w;return F::Status::PASS;
}
constexpr bool fixture() noexcept {
 const auto a=F::fixture_frame(false),b=F::fixture_frame(true);
 const G::Box old_box{{0,0,0},{6,4,1}},new_box{{0,0,0},{8,3,1}};
 Preview w{};
 return preview(a,b,{2,1},0,0,old_box,new_box,w)==F::Status::PASS&&
 w.geometry.changed_area==12&&w.footprint_increment.delta==0&&
 w.footprint_increment.linear==2&&w.footprint_increment.mixed==-2&&w.xy.increment.delta==25;
}
static_assert(fixture());
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
