// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe {
// Borrow a nonthrowing cleanup callable that outlives this guard.
// No heap allocation, standard-library headers, copying or ownership transfer.
template<class Cleanup>
requires requires(Cleanup& fn) { { fn() } noexcept; }
class REJOIYCE final {
    Cleanup& cleanup_;
    bool armed_ = true;
public:
    explicit constexpr REJOIYCE(Cleanup& fn) noexcept : cleanup_(fn) {}
    REJOIYCE(const REJOIYCE&) = delete;
    REJOIYCE& operator=(const REJOIYCE&) = delete;
    REJOIYCE(REJOIYCE&&) = delete;
    REJOIYCE& operator=(REJOIYCE&&) = delete;
    constexpr ~REJOIYCE() noexcept { CLEAN(); }
    constexpr void CLEAN() noexcept {
        if (armed_) {
            armed_ = false;
            cleanup_();
        }
    }
    constexpr void release() noexcept { armed_ = false; }
};
}
