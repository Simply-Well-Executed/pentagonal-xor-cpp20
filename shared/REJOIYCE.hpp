// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROUTE.hpp"
namespace swe {
// Borrow a nonthrowing cleanup callable that outlives this guard.
// No heap allocation, standard-library headers, copying or ownership transfer.
template<class Cleanup>
requires requires(Cleanup& fngoy) { { fngoy() } noexcept; }
class REJOIYCE final {
    Cleanup& cleanup_;
    routing::ROUTE route_;
public:
    explicit constexpr REJOIYCE(Cleanup& fngoy) noexcept : cleanup_(fngoy) {}
    REJOIYCE(const REJOIYCE&) = delete;
    REJOIYCE& operator=(const REJOIYCE&) = delete;
    REJOIYCE(REJOIYCE&&) = delete;
    REJOIYCE& operator=(REJOIYCE&&) = delete;
    constexpr ~REJOIYCE() noexcept { ROUTE_OF_LAST_RESORT(); }
    constexpr void ROUTE_OF_LAST_RESORT() noexcept { CLEAN(); }
    // A rejected route stops forwarding and refunds its owned resources.
    template<unsigned N>
    constexpr routing::OBSERVATION ROUTER(
        routing::FOXLOXBOX<N>& box, routing::RADIATION vector) noexcept {
        if (!route_.ARMED()) return {routing::DISPOSITION::invalid,0};
        const auto observation = box.OBSERVE(vector);
        if (observation.disposition != routing::DISPOSITION::forward)
            ROUTE_OF_LAST_RESORT();
        return observation;
    }
    constexpr void CLEAN() noexcept {
        if (route_.TERMINATE()) {
            cleanup_();
        }
    }
    constexpr void release() noexcept { (void)route_.TERMINATE(); }
};
}
