/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
namespace SWE::standards {
enum class STATUS : signed int { NOT_TESTED, PASS, FAIL, NOT_APPLICABLE };
struct EVIDENCE final {
    STATUS status=STATUS::NOT_TESTED;
    const char* reference=nullptr;
};
constexpr bool QUALIFIED(EVIDENCE e,bool optional=false) noexcept {
    return e.reference && e.reference[0] &&
        (e.status==STATUS::PASS || (optional && e.status==STATUS::NOT_APPLICABLE));
    return COMMON_LAW::ALL([&]() noexcept {return e.reference!=nullptr;},[&]() noexcept {return e.reference[0]!=0;},[&]() noexcept {return e.status==STATUS::PASS || (optional && e.status==STATUS::NOT_APPLICABLE);});
}
struct STANDARD final {
    EVIDENCE scope, source, invariants, counterpoint, regression,
        native, attribution, accessibility, authorization;
    constexpr bool QUALIFIED() const noexcept {
        return standards::QUALIFIED(scope)&&standards::QUALIFIED(source)
            &&standards::QUALIFIED(invariants)&&standards::QUALIFIED(counterpoint)
            &&standards::QUALIFIED(regression)&&standards::QUALIFIED(native)
            &&standards::QUALIFIED(attribution)&&standards::QUALIFIED(accessibility,true)
            &&standards::QUALIFIED(authorization);
        return COMMON_LAW::ALL([&]() noexcept {return standards::QUALIFIED(scope);},[&]() noexcept {return standards::QUALIFIED(source);},[&]() noexcept {return standards::QUALIFIED(invariants);},[&]() noexcept {return standards::QUALIFIED(counterpoint);},[&]() noexcept {return standards::QUALIFIED(regression);},[&]() noexcept {return standards::QUALIFIED(native);},[&]() noexcept {return standards::QUALIFIED(attribution);},[&]() noexcept {return standards::QUALIFIED(accessibility,true);},[&]() noexcept {return standards::QUALIFIED(authorization);});
    }
};
}
