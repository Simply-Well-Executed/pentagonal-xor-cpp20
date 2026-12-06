/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_AUDIT_TOPOLOGY_HPP
#define SWE_AUDIT_TOPOLOGY_HPP
#include "nullrpc.hpp"
#include "quantum_operand_lexicon.hpp"

namespace swe::audit_topology {
enum class AXIS : unsigned char {
    Unspecified, Operand, Mode, Content, HistoricalRoute
};

template<unsigned CONTENT, unsigned ROUTES,
         AXIS FIRST = AXIS::Unspecified,
         AXIS SECOND = AXIS::Unspecified>
struct MATRIX {
    static constexpr unsigned long long cardinality =
        static_cast<unsigned long long>(CONTENT) * ROUTES;
    static constexpr unsigned content = CONTENT;
    static constexpr unsigned routes = ROUTES;
    static constexpr AXIS first_axis = FIRST;
    static constexpr AXIS second_axis = SECOND;
};

using OPERANDS = MATRIX<swe::quantum_operands::operand_count,
                        swe::quantum_operands::mode_count,
                        AXIS::Operand, AXIS::Mode>;
using DOCUMENTS = MATRIX<7u, 6u, AXIS::Content, AXIS::HistoricalRoute>;

static_assert(OPERANDS::cardinality == 42ull);
static_assert(DOCUMENTS::cardinality == 42ull);
static_assert(OPERANDS::cardinality == DOCUMENTS::cardinality);
static_assert(OPERANDS::content != DOCUMENTS::content);
static_assert(OPERANDS::routes != DOCUMENTS::routes);
static_assert(OPERANDS::first_axis != DOCUMENTS::first_axis);
static_assert(OPERANDS::second_axis != DOCUMENTS::second_axis);

// Even identical extents cannot establish identical axis semantics.
using DOCUMENT_SHAPED_OPERANDS =
    MATRIX<7u, 6u, AXIS::Operand, AXIS::Mode>;
static_assert(DOCUMENT_SHAPED_OPERANDS::cardinality ==
              DOCUMENTS::cardinality);
static_assert(DOCUMENT_SHAPED_OPERANDS::first_axis !=
              DOCUMENTS::first_axis);

// This is a structural witness, not an entropy evaluator,
// a Git reconstruction algorithm or a general topology proof.
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return OPERANDS::cardinality==DOCUMENTS::cardinality && OPERANDS::first_axis!=DOCUMENTS::first_axis; }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,OPERANDS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::audit_topology
#endif
