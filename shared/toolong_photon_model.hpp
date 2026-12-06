/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
// Copyright (c) 2026 Paul Allen Cheek
// Experimental photon-count gain/dispersion, exact rational statistics.
// This counts observed samples; it does not derive quantum dynamics.
#ifndef SWE_TOOLONG_PHOTON_MODEL_HPP
#define SWE_TOOLONG_PHOTON_MODEL_HPP
#include "toolong_ratio.hpp"
#include <stdexcept>
#include <vector>
namespace swe {
struct photon_count_report {
    toolong trials{0};
    toolong total_detected{0};
    toolong_ratio gain{};                // total output / total input counts
    toolong_ratio mean{};                // mean detected count per trial
    toolong_ratio dispersion{};          // population variance, count squared
    toolong_ratio fano{};                // variance / mean, if mean positive
    bool fano_defined{false};
};
[[nodiscard]] inline photon_count_report inspect_photon_counts(
    const toolong& input_per_trial, const std::vector<toolong>& observations) {
    if (input_per_trial <= toolong{0} || observations.empty())
        throw std::invalid_argument("photon model: positive input and samples required");
    photon_count_report r;
    r.trials = toolong::from_unsigned(observations.size());
    toolong squares{0};
    for (const auto& measured : observations) {
        if (measured.negative())
            throw std::invalid_argument("photon model: negative event count");
        r.total_detected += measured;
        squares += measured * measured;
    }
    r.gain = {r.total_detected, input_per_trial * r.trials};
    r.mean = {r.total_detected, r.trials};
    const toolong variance_num = r.trials * squares -
                                  r.total_detected * r.total_detected;
    if (variance_num.negative())
        throw std::logic_error("photon model: variance invariant violated");
    r.dispersion = {variance_num, r.trials * r.trials};
    r.fano_defined = !r.total_detected.is_zero();
    if (r.fano_defined) r.fano = r.dispersion / r.mean;
    return r;
}
// IAMKARATE: bounded conceptual vacuum photon experiment.
// SI constants exact by definition; no interaction or device model.
namespace iamkarate {
using NUMBER=toolong_ratio;
inline NUMBER INTEGER(long long n){return NUMBER{toolong{n}};}
inline NUMBER C(){return INTEGER(299792458);}
inline NUMBER H(){return {toolong{662607015},toolong::power(toolong{10},42)};}
enum class STATUS {HOLD,PASS,INVALID};
struct PHOTON {NUMBER frequency_hz,energy_j,momentum_kg_m_s,wavelength_m;};
struct HLD {const char* protocol="IAMKARATE/VACUUM/1";};
struct LLD {PHOTON photon;STATUS status=STATUS::HOLD;};
inline LLD OBSERVE(const NUMBER& frequency){
 if(frequency.numerator()<=toolong{0})return {{},STATUS::INVALID};
 const NUMBER energy=H()*frequency;
 return {{frequency,energy,energy/C(),C()/frequency},STATUS::PASS};
}
inline bool VERIFY(const LLD& state){
 const auto& p=state.photon;
 return state.status==STATUS::PASS&&p.frequency_hz.numerator()>toolong{0}&&
 p.energy_j==H()*p.frequency_hz&&p.momentum_kg_m_s*C()==p.energy_j&&
 p.wavelength_m*p.frequency_hz==C();
}
struct DREAM {NUMBER elapsed_seconds;}; // caller-selected propagation interval
struct PROPAGATION {LLD source;DREAM target;NUMBER distance_m;STATUS status;};
inline PROPAGATION PROPAGATE(const LLD& source,const DREAM& target){
 if(!VERIFY(source)||target.elapsed_seconds.numerator().negative())
  return {source,target,{},STATUS::INVALID};
 return {source,target,C()*target.elapsed_seconds,STATUS::PASS};
}
inline rounded_toolong_ratio RENDER_DISTANCE(const PROPAGATION& p,const toolong& scale){
 if(p.status!=STATUS::PASS||!VERIFY(p.source)||p.target.elapsed_seconds.numerator().negative()||
 !(p.distance_m==C()*p.target.elapsed_seconds))return {};
 return round_first(p.distance_m,scale);
}
} // namespace iamkarate
} // namespace swe
#endif // SWE_TOOLONG_PHOTON_MODEL_HPP
