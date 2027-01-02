/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../FLOMOTION_R01.hpp"
#include "BIOFIZZ_ENGINE2D3D_R01.hpp"
// XX candidate: read-only composition, not an accepted publication path.
namespace GLONASS::BIOFIZZ::FLOMOTION_XX_R01 {
namespace F=::GLONASS::FLOMOTION_R01;
namespace G=ENGINE2D3D_R01;
struct Preview {F::Folded fold{};G::Geometry geometry{};};
// Caller supplies valid stable snapshots. Geometry and raster witnesses are
// deliberately distinct: a world-to-screen binding is not established.
// No render cache update, scene mutation, scheduler or frame eviction.
constexpr F::Status preview(const F::ZCLINE::Frame& a,const F::ZCLINE::Frame& b,
 F::PiPiPi::Layout l,const G::Box& old_box,const G::Box& new_box,Preview& out) noexcept {
 Preview w{};
 if(F::xy_fold(a,b,l,w.fold)!=F::Status::PASS||
    G::geometry(old_box,new_box,w.geometry)!=G::Status::PASS)return F::Status::REJECTED;
 out=w;return F::Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
constexpr bool fixture() noexcept {
 F::ZCLINE::Frame a{},b{};a.key={1,2,3,4,5,0};b.key={1,2,3,4,6,1};
 a.width=a.height=b.width=b.height=1;
 a.cell[0]=b.cell[0]={F::ZCLINE::Evidence::OBSERVED,0,0,1};
 const G::Box old_box{{0,0,0},{6,4,1}},new_box{{0,0,0},{8,3,1}};
 Preview p{};
 return preview(a,b,{1,1},old_box,new_box,p)==F::Status::PASS&&
 p.geometry.footprint.change==0&&p.geometry.changed_area==12&&p.fold.motion.work.reuse==1;
}
static_assert(fixture());
}
