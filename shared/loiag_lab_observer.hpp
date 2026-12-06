/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_LOIAG_LAB_OBSERVER_HPP
#define SWE_LOIAG_LAB_OBSERVER_HPP
#include "loiag_custody.hpp"
#include "physics_lab_units.hpp"
#include "RULER.hpp"
#include "physics_lab_formulium.hpp"
namespace swe::loiag_lab_observer {
namespace L=swe::loiag_custody;
namespace O=swe::optimization_custody;
namespace R=SWE::physical_sciences::RULER;
namespace F=SWE::PHYSICS_LAB::FORMULIUM;
struct VALUE_REPORT {R::VALUE source{},candidate{};bool present{},comparable{};};
constexpr VALUE_REPORT VALUE(R::VALUE a,R::VALUE b,bool present) noexcept {
    VALUE_REPORT w{a,b,present,false};
    if(!present||!R::VALID(a)||!R::VALID(b)||a.unit!=b.unit||a.kind!=b.kind||
       BOND::ALARM(a.source_id,b.source_id)||BOND::ALARM(a.protocol_id,b.protocol_id)||
       a.uncertainty_id!=b.uncertainty_id||a.calibration_id!=b.calibration_id) return w;
    for(unsigned i=0;i<7;++i)if(a.dimension.exponent[i]!=b.dimension.exponent[i])return w;
    w.comparable=true;return w;
}
// Comparability is not equality or empirical validation.
constexpr bool EXACT_MATCH(const VALUE_REPORT& w) noexcept {
    return w.comparable&&w.source.exact.negative==w.candidate.exact.negative&&
      w.source.exact.numerator==w.candidate.exact.numerator&&
      w.source.exact.denominator==w.candidate.exact.denominator;
}
struct DEPENDENCY_REPORT { F::TOOLONG_LAB::SPECIMEN source; bool verified{}; };
constexpr DEPENDENCY_REPORT DEPENDENCY(F::TOOLONG_LAB::SPECIMEN s) noexcept {
    return {s,F::TOOLONG_LAB::VERIFY(s)};
}
struct HAODA_REPORT { CULTURES::ALARM status{CULTURES::ALARM::HOLD}; bool present{}; };
constexpr HAODA_REPORT HAODA(const CULTURES::HAODA& h,bool present) noexcept {
    return {present?h.EVALUATE():CULTURES::ALARM::HOLD,present};
}
constexpr bool VERIFY() noexcept {
    constexpr auto a=R::LENGTH_POWER(5,1,1,1);
    constexpr auto b=R::LENGTH_POWER(5,2,1,1);
    return EXACT_MATCH(VALUE(a,a,true))&&!VALUE(a,b,true).comparable&&
        !VALUE(a,a,false).comparable&&DEPENDENCY(F::TOOLONG_LAB::OBSERVE()).verified;
}
struct ORG final {};
struct INT final {static constexpr bool VERIFY() noexcept {return swe::loiag_lab_observer::VERIFY();}};
using LOCAL=SWE::nullRPC<ORG,VALUE_REPORT,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::loiag_lab_observer
#endif
