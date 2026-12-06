/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once

#include "FARSI.hpp"
namespace swe::burnedratebits {
constexpr unsigned WIDTH(farsi::WORD cardinality) noexcept {
    if(!cardinality) return 0;
    unsigned bits=0;
    for(auto v=cardinality-1;v;v>>=1u) ++bits;
    return bits;
}
constexpr unsigned BYTES(unsigned bits) noexcept {
    return bits/8u+static_cast<unsigned>(bits%8u!=0u);
}
inline constexpr unsigned ROUTE_BITS=WIDTH(farsi::CARDINALITY);
inline constexpr unsigned ROUTE_BYTES=BYTES(ROUTE_BITS);
static_assert(ROUTE_BITS==46u&&ROUTE_BYTES==6u);
}
