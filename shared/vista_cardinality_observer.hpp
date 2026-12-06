/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_VISTA_CARDINALITY_OBSERVER_HPP
#define SWE_VISTA_CARDINALITY_OBSERVER_HPP
#include "nullrpc.hpp"
#include "observation_cardinality.hpp"
#include "pentagonal_vista_9x9.hpp"
namespace swe::vista_cardinality_observer {
namespace A=swe::observation_cardinality;
namespace V=swe::pentagonal::vista9x9;
inline constexpr A::SOURCE PLAN{V::loop_count,V::gate_count,V::vista_pass_count,true};
inline constexpr auto COUNTS=A::INSPECT(PLAN);
static_assert(COUNTS.valid && COUNTS.execution_count==54);
static_assert(COUNTS.observation_passes==27 && COUNTS.snapshot_count==162);
static_assert(COUNTS.scheduled_steps==81);
// Explicit presence required; default Report is not a run receipt.
struct WITNESS {
    const V::Report& source;
    A::COMPARISON counts;
    bool flow_consistency_reported;
};
inline WITNESS OBSERVE(const V::Report& report,bool present,bool protocol_matched,
 A::C::OUTCOME expected=A::C::OUTCOME::UNOBSERVED) noexcept {
    return {report,A::COMPARE(PLAN,{report.complete_loops,report.gate_ticks,
        report.vista_ticks,report.gate_observations,report.extended_ticks,present},
        protocol_matched,expected),present && report.control_flow_consistent};
}
inline WITNESS OBSERVE(const V::Report&&,bool,bool,A::C::OUTCOME=A::C::OUTCOME::UNOBSERVED)=delete;
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return COUNTS.valid && COUNTS.scheduled_steps==81 && COUNTS.snapshot_count==162; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::vista_cardinality_observer
#endif
