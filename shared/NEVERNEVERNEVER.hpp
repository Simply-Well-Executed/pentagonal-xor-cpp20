// SPDX-License-Identifier: 0BSD
#pragma once
namespace NEVERNEVERNEVER {
enum class CONDITION : unsigned char {NULL0,INVALID,EXCEPTION};
enum class REASON : unsigned char {MISSING,FAILED_GATE,ARITHMETIC_OVERFLOW,CAPACITY,DUPLICATE,UNSUPPORTED,THROWN,UNKNOWN_THROW};
struct EVENT {CONDITION condition;REASON reason;unsigned long long provenance;unsigned gate;};
enum class DISPOSITION : unsigned char {HOLD,TRASH};
constexpr DISPOSITION ROUTE(EVENT e) noexcept {
    return e.condition==CONDITION::NULL0?DISPOSITION::HOLD:DISPOSITION::TRASH;
}
}
