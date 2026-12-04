// SPDX-License-Identifier: 0BSD
#pragma once
#include "FOXLOXBOX.hpp"
namespace swe {
namespace routing {
class ROUTE final {
    bool armed_ = true;
public:
    constexpr ROUTE() noexcept = default;
    ROUTE(const ROUTE&) = delete;
    ROUTE& operator=(const ROUTE&) = delete;
    constexpr bool TERMINATE() noexcept {
        if (!armed_) return false;
        armed_ = false;
        return true;
    }
    constexpr bool ARMED() const noexcept { return armed_; }
};
// Serialized accounting only. Concurrent callers require external synchronization.
class TOKEN_POOL final {
    unsigned long long capacity_;
    unsigned long long available_;
public:
    explicit constexpr TOKEN_POOL(unsigned long long n) noexcept
        : capacity_(n), available_(n) {}
    TOKEN_POOL(const TOKEN_POOL&) = delete;
    TOKEN_POOL& operator=(const TOKEN_POOL&) = delete;
    constexpr bool ACQUIRE(unsigned long long n) noexcept {
        if (n > available_) return false;
        available_ -= n;
        return true;
    }
    constexpr bool REFUND(unsigned long long n) noexcept {
        if (n > capacity_ - available_) return false;
        available_ += n;
        return true;
    }
    constexpr unsigned long long AVAILABLE() const noexcept { return available_; }
    constexpr bool INVARIANT() const noexcept { return available_ <= capacity_; }
};
}
}
