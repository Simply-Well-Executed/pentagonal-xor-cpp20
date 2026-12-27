/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_PRECISION_R03.hpp"
// XY folds logical instruments only. No BIOFIZZ or hardware dependency.
namespace GLONASS::FLOMOTION_HYPERNOVA_R03 {
namespace P=FLOMOTION_PRECISION_R03;
using U=P::U;using Status=P::Status;
struct Request {
 P::ThermalInput before{},after{};
 U debye_x_hundredths{},debye_term_budget{};unsigned debye_absolute_digits{};
 U prism_tick{};
};
struct Report {
 Request input{};
 P::Evolution thermal{};
 P::Debye equilibrium{};
 P::Prism geometry{};
 P::Octahedron dimensionality{};
 U exponential_terms_evaluated{},dice_sequences{};
};
// Independent domains in one report; no inferred causal/physical binding.
constexpr Status xy_fold(const Request& in,Report& out) noexcept {
 Report z{};z.input=in;
 auto s=P::evolve(in.before,in.after,z.thermal);if(s!=Status::PASS)return s;
 s=P::debye(in.debye_x_hundredths,in.debye_term_budget,in.debye_absolute_digits,z.equilibrium);
 if(s!=Status::PASS)return s;
 s=P::prism(in.prism_tick,z.geometry);if(s!=Status::PASS)return s;
 if(!P::octahedron(z.dimensionality))return Status::REJECTED;
 z.exponential_terms_evaluated=z.equilibrium.route==P::Route::EXPONENTIAL?z.equilibrium.terms+1:0;
 z.dice_sequences=z.dimensionality.outcomes;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
