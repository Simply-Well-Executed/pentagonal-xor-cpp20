/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_PROGRESSIVE_R04.hpp"
#include "FLOMOTION_HYPERNOVA_R03.hpp"
// Four-instrument XY; BIOFIZZ excluded. Prior R03 API retained.
namespace GLONASS::FLOMOTION_HYPERNOVA_R04 {
namespace G=FLOMOTION_PROGRESSIVE_R04;
namespace P=G::P;
namespace R=FLOMOTION_HYPERNOVA_R03;
using U=G::U;using Status=G::Status;
struct Request {R::Request base{};U work_budget{},horizon_ms{};};
struct Report {
 Request input{};
 P::Evolution thermal{};
 G::Report equilibrium{};
 G::Boundary thermal_boundary{};
 P::Prism geometry{};
 G::Inverse equal_area_grid{};
 P::Octahedron dimensionality{};
};
constexpr Status xy_fold(const Request& in,Report& out) noexcept {
 if(in.horizon_ms<in.base.after.key.elapsed_ms||in.horizon_ms>P::K::T::LIMIT)return Status::REJECTED;
 Report z{};z.input=in;
 const auto& b=in.base;
 auto s=P::evolve(b.before,b.after,z.thermal);if(s!=Status::PASS)return s;
 s=G::evaluate({b.debye_x_hundredths,b.debye_term_budget,in.work_budget,b.debye_absolute_digits},z.equilibrium);
 if(s!=Status::PASS)return s;
 if(!G::audit(z.equilibrium))return Status::HOLD;
 auto horizon=b.after.transfer;horizon.duration_ms=in.horizon_ms;
 // Hypothetical fixed parameters from the later observation, not a
 // reconstructed thermal trajectory or authorization to operate hardware.
 s=G::boundary(horizon,b.after.upper_mj,z.thermal_boundary);if(s!=Status::PASS)return s;
 s=P::prism(b.prism_tick,z.geometry);if(s!=Status::PASS)return s;
 s=G::inverse_prism(z.geometry.area_squared,z.equal_area_grid);if(s!=Status::PASS)return s;
 bool found=false;for(U i=0;i<z.equal_area_grid.count;++i)if(z.equal_area_grid.tick[i]==b.prism_tick)found=true;
 if(!found||!P::octahedron(z.dimensionality))return Status::REJECTED;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
