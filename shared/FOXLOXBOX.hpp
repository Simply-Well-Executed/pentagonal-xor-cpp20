// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOND.hpp"
namespace swe::routing {
using ROUTE_ID = unsigned long long;
// Logical IDs, not raw memory addresses. Tags must be unique within an operation.
struct RADIATION final { ROUTE_ID tag, ingress, egress; };
enum class DISPOSITION : unsigned char { forward, loop, full, invalid };
struct OBSERVATION final { DISPOSITION disposition; ROUTE_ID count; };
template<unsigned N> requires (N > 0)
class FOXLOXBOX final {
    struct ENTRY { RADIATION vector{}; ROUTE_ID count{}; };
    ENTRY entries_[N]{};
    unsigned used_{};
    ROUTE_ID discarded_{};
    static constexpr void INCREMENT(ROUTE_ID& n) noexcept {
        if (n != ~ROUTE_ID{0}) ++n;
    }
    constexpr OBSERVATION DROP(DISPOSITION reason, ROUTE_ID count) noexcept {
        INCREMENT(discarded_);
        return {reason,count};
    }
public:
    constexpr FOXLOXBOX() noexcept = default;
    FOXLOXBOX(const FOXLOXBOX&) = delete;
    FOXLOXBOX& operator=(const FOXLOXBOX&) = delete;
    // One serialized ledger per traversal. Repeated arrival at a logical router
    // is a loop under this protocol, even if its next hop changes.
    constexpr OBSERVATION OBSERVE(RADIATION vector) noexcept {
        if (!vector.tag || !vector.ingress || !vector.egress)
            return DROP(DISPOSITION::invalid,0);
        for (unsigned i=0;i<used_;++i) {
            auto& entry=entries_[i];
            if (!swe::BOND::ALARM(entry.vector.tag,vector.tag) &&
                !swe::BOND::ALARM(entry.vector.ingress,vector.ingress)) {
                INCREMENT(entry.count);
                return DROP(DISPOSITION::loop,entry.count);
            }
        }
        if (used_ == N) return DROP(DISPOSITION::full,0);
        entries_[used_++] = {vector,1};
        return {DISPOSITION::forward,1};
    }
    constexpr ROUTE_ID DISCARDED() const noexcept { return discarded_; }
    constexpr unsigned SIZE() const noexcept { return used_; }
};
// No payload retention, memory erasure, random overwrite, or shared-thread
// atomicity is implied. External synchronization is required for shared use.
}
