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

// ROUTE C++20 three-node traversal.
// C/I/A are project node labels, not a reference to a real-world agency.
// Any node may be an entrance. Forward cycles C -> I -> A -> C.
// Special rule: a reverse traversal beginning at I is incomplete at C;
// it must U-turn and traverse forward until it hits A.
enum class ROUTE_NODE : unsigned char { C, I, A };

constexpr ROUTE_NODE FORWARD(ROUTE_NODE n) noexcept {
    switch(n) {
        case ROUTE_NODE::C:return ROUTE_NODE::I;
        case ROUTE_NODE::I:return ROUTE_NODE::A;
        default:return ROUTE_NODE::C;
    }
}
constexpr ROUTE_NODE REVERSE(ROUTE_NODE n) noexcept {
    switch(n) {
        case ROUTE_NODE::C:return ROUTE_NODE::A;
        case ROUTE_NODE::I:return ROUTE_NODE::C;
        default:return ROUTE_NODE::I;
    }
}

struct ROUTE_TRACE final {
    ROUTE_NODE start;
    ROUTE_NODE first;
    ROUTE_NODE uturn;
    ROUTE_NODE hit;
    bool reversed;
    bool uturned;
    bool hit_a;
};

constexpr ROUTE_TRACE GO_FORWARD(ROUTE_NODE start) noexcept {
    const auto next=FORWARD(start);
    return {start,next,next,next,false,false,next==ROUTE_NODE::A};
}

constexpr ROUTE_TRACE REVERSE_I_UTURN_A() noexcept {
    constexpr auto start=ROUTE_NODE::I;
    constexpr auto first=REVERSE(start);       // I -> C
    constexpr auto uturn=first;                // turn at C
    constexpr auto through_i=FORWARD(uturn);   // C -> I
    constexpr auto hit=FORWARD(through_i);     // I -> A
    return {start,first,uturn,hit,true,true,hit==ROUTE_NODE::A};
}

constexpr bool VALID(const ROUTE_TRACE& trace) noexcept {
    if(trace.reversed&&trace.start==ROUTE_NODE::I)
        return trace.uturned&&trace.hit==ROUTE_NODE::A&&trace.hit_a;
    return true;
}

constexpr auto ROUTE_C=GO_FORWARD(ROUTE_NODE::C);
constexpr auto ROUTE_I=GO_FORWARD(ROUTE_NODE::I);
constexpr auto ROUTE_A=GO_FORWARD(ROUTE_NODE::A);
constexpr auto ROUTE_REVERSE_I=REVERSE_I_UTURN_A();
static_assert(ROUTE_C.first==ROUTE_NODE::I);
static_assert(ROUTE_I.first==ROUTE_NODE::A);
static_assert(ROUTE_A.first==ROUTE_NODE::C);
static_assert(ROUTE_REVERSE_I.first==ROUTE_NODE::C);
static_assert(ROUTE_REVERSE_I.uturn==ROUTE_NODE::C);
static_assert(ROUTE_REVERSE_I.hit==ROUTE_NODE::A);
static_assert(VALID(ROUTE_REVERSE_I));

inline constexpr bool C_CAN_START=true;
inline constexpr bool I_CAN_START=true;
inline constexpr bool A_CAN_START=true;
inline constexpr bool REVERSE_I_MUST_UTURN=true;
inline constexpr bool REVERSE_I_MUST_HIT_A=true;
inline constexpr bool HIT_A_FORCES_CONCLUSION=false;
inline constexpr bool ROUTE_EQUALS_OWNERSHIP=false;
inline constexpr bool ROUTE_EQUALS_RELATIONSHIP=false;
inline constexpr bool ROUTE_EQUALS_AUTHORITY=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;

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
