// SPDX-License-Identifier: 0BSD
#pragma once
#include "TRASH.hpp"
#include "REJOIYCE.hpp"
namespace RECYCLING {
inline constexpr bool REFUND_RESOURCES=true,PRESERVE_LESSONS=true,REUSE_VALID_MATERIAL=true,REINTRODUCE_INVALID=false;
struct RECEIPT {TRASH::RECEIPT discarded;bool refunded;};
// Serialized ownership: caller must provide the actual owned acquisition.
// REJOIYCE makes the cleanup invocation idempotent, not the external pool concurrent.
class LEASE final {
    swe::routing::TOKEN_POOL& pool_;
    unsigned long long amount_;
    bool owned_;
    bool refunded_{};
public:
    constexpr LEASE(swe::routing::TOKEN_POOL& pool,unsigned long long n) noexcept:
        pool_(pool),amount_(n),owned_(n!=0&&pool.ACQUIRE(n)) {}
    LEASE(const LEASE&)=delete;
    LEASE& operator=(const LEASE&)=delete;
    constexpr ~LEASE() noexcept {REFUND();}
    constexpr bool ACQUIRED() const noexcept {return owned_;}
    constexpr bool REFUNDED() const noexcept {return refunded_;}
    constexpr void REFUND() noexcept {
        if(owned_){refunded_=pool_.REFUND(amount_);owned_=false;}
    }
    constexpr RECEIPT RECOVER(NEVERNEVERNEVER::EVENT e) noexcept {
        REFUND();return {TRASH::DISCARD(e),refunded_};
    }
};
}
