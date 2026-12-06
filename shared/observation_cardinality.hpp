/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OBSERVATION_CARDINALITY_HPP
#define SWE_OBSERVATION_CARDINALITY_HPP
#include "nullrpc.hpp"
#include "conformance_custody.hpp"
namespace swe::observation_cardinality {
using U64 = unsigned long long;
namespace C = swe::conformance_custody;
enum class STATE : unsigned char { HOLD, OVERFLOW, VALID };
struct SOURCE {
    U64 loops{}, gates_per_loop{}, passes_per_loop{};
    bool present{};
};
struct WITNESS {
    SOURCE source{};
    U64 execution_count{}, observation_passes{}, snapshot_count{}, scheduled_steps{};
    bool valid{};
    STATE state{STATE::HOLD};
};
constexpr bool FITS(U64 a,U64 b) noexcept { return b==0ULL || a<=~0ULL/b; }
// Planned cardinality, not observed execution. Each pass reads every gate.
constexpr WITNESS INSPECT(SOURCE s) noexcept {
    WITNESS w{}; w.source=s;
    if(!s.present) return w;
    w.state=STATE::OVERFLOW;
    if(!FITS(s.loops,s.gates_per_loop)||!FITS(s.loops,s.passes_per_loop)) return w;
    const U64 e=s.loops*s.gates_per_loop,p=s.loops*s.passes_per_loop;
    if(!FITS(e,s.passes_per_loop)||e>~0ULL-p) return w;
    w.execution_count=e; w.observation_passes=p;
    w.snapshot_count=e*s.passes_per_loop; w.scheduled_steps=e+p;
    w.valid=true; w.state=STATE::VALID;
    return w;
}
struct OBSERVED {
    U64 loops{}, execution_count{}, observation_passes{}, snapshot_count{}, scheduled_steps{};
    bool present{};
};
struct COMPARISON {
    WITNESS plan{};
    OBSERVED observed{};
    unsigned mismatch_mask{};
    C::WITNESS conformance{};
    constexpr C::STATE state() const noexcept { return C::INSPECT(conformance); }
};
// Mask bits: completed loops, executions, passes, snapshots, scheduled steps.
// Evidence is a supplied count record, not authenticated execution telemetry.
constexpr COMPARISON COMPARE(SOURCE s,OBSERVED o,bool protocol_matched,
 C::OUTCOME expected=C::OUTCOME::UNOBSERVED) noexcept {
    COMPARISON w{}; w.plan=INSPECT(s); w.observed=o;
    w.conformance.expected=expected;
    w.conformance.protocol_matched=protocol_matched;
    if(!w.plan.valid||!o.present||!protocol_matched) return w;
    w.mismatch_mask=(o.loops!=s.loops?1u:0u) |
      (o.execution_count!=w.plan.execution_count?2u:0u) |
      (o.observation_passes!=w.plan.observation_passes?4u:0u) |
      (o.snapshot_count!=w.plan.snapshot_count?8u:0u) |
      (o.scheduled_steps!=w.plan.scheduled_steps?16u:0u);
    w.conformance.observed=w.mismatch_mask?C::OUTCOME::FAULT:C::OUTCOME::SUCCESS;
    return w;
}
static_assert(INSPECT({}).state==STATE::HOLD);
static_assert(INSPECT({0,6,3,true}).valid);
static_assert(INSPECT({0,6,3,true}).snapshot_count==0);
static_assert(INSPECT({~0ULL,2,0,true}).state==STATE::OVERFLOW);
static_assert(INSPECT({~0ULL,0,2,true}).state==STATE::OVERFLOW);
static_assert(INSPECT({1,~0ULL/2,3,true}).state==STATE::OVERFLOW);
static_assert(INSPECT({1,~0ULL,1,true}).state==STATE::OVERFLOW);
static_assert(INSPECT({1,~0ULL,0,true}).execution_count==~0ULL);
static_assert(INSPECT({9,6,3,true}).execution_count==54);
static_assert(INSPECT({9,6,3,true}).observation_passes==27);
static_assert(INSPECT({9,6,3,true}).snapshot_count==162);
static_assert(INSPECT({9,6,3,true}).scheduled_steps==81);
static_assert(COMPARE({9,6,3,true},{},true,C::OUTCOME::SUCCESS).state()==C::STATE::HOLD);
static_assert(COMPARE({9,6,3,true},{9,54,27,162,81,true},true).state()==C::STATE::HOLD);
static_assert(COMPARE({9,6,3,true},{9,54,27,162,81,true},false,C::OUTCOME::SUCCESS).state()==C::STATE::HOLD);
static_assert(COMPARE({9,6,3,true},{9,54,27,162,81,true},true,C::OUTCOME::SUCCESS).state()==C::STATE::PASS);
static_assert(COMPARE({9,6,3,true},{9,54,27,161,81,true},true,C::OUTCOME::SUCCESS).mismatch_mask==8);
static_assert(COMPARE({9,6,3,true},{9,54,27,161,81,true},true,C::OUTCOME::FAULT).state()==C::STATE::PASS);
static_assert(COMPARE({9,6,3,true},{0,0,0,0,0,true},true,C::OUTCOME::SUCCESS).mismatch_mask==31);
static_assert(COMPARE({9,6,3,true},{0,0,0,0,0,true},true,C::OUTCOME::SUCCESS).state()==C::STATE::FAIL);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return INSPECT({9,6,3,true}).snapshot_count==162 && !INSPECT({~0ULL,2,3,true}).valid; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,COMPARISON,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::observation_cardinality
#endif
