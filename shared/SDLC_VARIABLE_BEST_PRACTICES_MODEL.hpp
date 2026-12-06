/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace SWE::SDLC_VARIABLE_BEST_PRACTICES_MODEL {
// Explicit signed input and unsigned output; no unsupported generic conversions.
constexpr bool USER_TYPE_CASING_NOT_GUESSING(
    long long value, long long minimum, long long maximum,
    unsigned long long& output) noexcept {
    if(minimum<0 || minimum>maximum || value<minimum || value>maximum)
        return false;
    output=static_cast<unsigned long long>(value);
    return true;
}
inline constexpr long long MINIMUM_HZ=0;
inline constexpr long long DEFAULT_HZ=37;
inline constexpr long long MAXIMUM_HZ=300;
constexpr bool RESPIRATION(long long requested_hz, bool resource_required,
                           unsigned& effective_hz) noexcept {
    unsigned long long validated=0;
    if(!USER_TYPE_CASING_NOT_GUESSING(requested_hz,MINIMUM_HZ,MAXIMUM_HZ,validated))
        return false;
    effective_hz=resource_required?0u:static_cast<unsigned>(validated);
    return true;
}
struct ORG final {using INPUT=long long;};
struct IMP final {
    static constexpr bool RUN(ORG::INPUT v,long long lo,long long hi,
                              unsigned long long& out) noexcept {
        return USER_TYPE_CASING_NOT_GUESSING(v,lo,hi,out);
    }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        unsigned long long out=37;
        return !IMP::RUN(-1,0,300,out)&&out==37&&
            IMP::RUN(300,0,300,out)&&out==300;
    }
};
using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
}
