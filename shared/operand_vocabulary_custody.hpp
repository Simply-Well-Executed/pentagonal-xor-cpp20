/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OPERAND_VOCABULARY_CUSTODY_HPP
#define SWE_OPERAND_VOCABULARY_CUSTODY_HPP
#include "nullrpc.hpp"
#include "quantum_operand_lexicon.hpp"
namespace swe::operand_custody {
namespace q = swe::quantum_operands;
// Reuse source identities; do not create a competing mode registry.
using MODE = q::Mode;
using SLOT = q::ModeSlot;
enum class MEASUREMENT : unsigned char {
    GainRatio, StatisticalDispersion, PerturbationStability, ShannonEntropy
};
struct MEASUREMENT_SLOT {
    MEASUREMENT kind;
    bool domain_defined;
};
inline constexpr MEASUREMENT_SLOT entropy_observation{
    MEASUREMENT::ShannonEntropy, false};
static_assert(q::operand_count == 14u);
static_assert(q::mode_count == 3u);
static_assert(q::conceptual_mode_slots == 42u);
static_assert(q::record_count == 24u);
static_assert(!entropy_observation.domain_defined);
static_assert(!q::evaluable(*q::lookup_exact("=p", 2u)));
static_assert(q::lookup_exact("=p", 2u)->mode == MODE::Stability);
static_assert(q::lookup_exact("=/", 2u)->notation == q::Notation::Inferred);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return !entropy_observation.domain_defined && q::conceptual_mode_slots==42; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,MEASUREMENT_SLOT,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::operand_custody
#endif
