/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_TRANSACTIONAL_CUSTODY_HPP
#define SWE_TRANSACTIONAL_CUSTODY_HPP
#include "nullrpc.hpp"
namespace swe::transactional_custody {
using U64 = unsigned long long;
struct LANE {
    U64 capacity{};
    U64 occupied{};
};
struct TRIPLET {
    LANE x;
    LANE y;
    LANE z;
};
constexpr bool VALID(LANE lane) noexcept {
    return lane.occupied <= lane.capacity;
}
constexpr bool AVAILABLE(LANE lane) noexcept {
    return lane.occupied < lane.capacity;
}
constexpr bool CAN_APPEND(TRIPLET t) noexcept {
    return t.x.occupied == t.y.occupied &&
           t.y.occupied == t.z.occupied &&
           AVAILABLE(t.x) && AVAILABLE(t.y) && AVAILABLE(t.z);
}
enum class STATUS : unsigned char {
    HOLD, INVALID, MISMATCH, CAPACITY_REQUIRED, ELIGIBLE
};
struct WITNESS {
    TRIPLET source;
    STATUS status;
};
// A structural preflight only: no allocation, writes, synchronization,
// observation validation, trusted authorization or commit is performed.
constexpr WITNESS INSPECT(TRIPLET t) noexcept {
    if (!VALID(t.x) || !VALID(t.y) || !VALID(t.z))
        return {t, STATUS::INVALID};
    if (t.x.occupied != t.y.occupied || t.y.occupied != t.z.occupied)
        return {t, STATUS::MISMATCH};
    return {t, CAN_APPEND(t) ? STATUS::ELIGIBLE : STATUS::CAPACITY_REQUIRED};
}
static_assert(CAN_APPEND({{256,130},{256,130},{256,130}}));
static_assert(!CAN_APPEND({{256,130},{256,130},{130,130}}));
static_assert(!CAN_APPEND({{256,130},{256,129},{256,130}}));
static_assert(INSPECT({}).status == STATUS::CAPACITY_REQUIRED);
static_assert(INSPECT({{1,0},{2,0},{3,0}}).status == STATUS::ELIGIBLE);
static_assert(INSPECT({{1,2},{3,2},{3,2}}).status == STATUS::INVALID);
static_assert(INSPECT({{256,130},{256,129},{256,130}}).status == STATUS::MISMATCH);
static_assert(INSPECT({{256,130},{256,130},{130,130}}).status == STATUS::CAPACITY_REQUIRED);
static_assert(INSPECT({{~0ULL,~0ULL},{~0ULL,~0ULL},{~0ULL,~0ULL}}).status
              == STATUS::CAPACITY_REQUIRED);
static_assert(INSPECT({{256,130},{256,129},{256,130}}).source.y.occupied == 129);
// Local interface fixture only; not native/runtime isolation qualification.
struct LOCAL_ORG final {};
struct LOCAL_INT final {
    static constexpr bool VERIFY() noexcept { return CAN_APPEND({{2,1},{2,1},{2,1}}) && !CAN_APPEND({{2,1},{2,1},{1,1}}); }
};
using LOCAL=SWE::nullRPC<LOCAL_ORG,WITNESS,LOCAL_INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::transactional_custody
#endif
