/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once

#include "FARSI.hpp"
#include "BURNEDRATEBITS.hpp"
namespace swe::symbols {
// Canonical six-byte little-endian transport; unused bits must be zero.
struct FRAME { farsi::BYTE bytes[6]{}; bool valid{}; };
constexpr FRAME ENCODE(farsi::SYMBOL s) noexcept {
    if(!s.valid||s.identity>=farsi::CARDINALITY) return {};
    FRAME f{};f.valid=true;
    for(unsigned i=0;i<6u;++i)
        f.bytes[i]=static_cast<farsi::BYTE>((s.identity>>(8u*i))&255u);
    return f;
}
constexpr farsi::SYMBOL DECODE(const FRAME& f) noexcept {
    if(!f.valid||(f.bytes[5]&0xC0u)) return {};
    farsi::WORD id=0;
    for(unsigned i=0;i<6u;++i) id|=static_cast<farsi::WORD>(f.bytes[i])<<(8u*i);
    if(id>=farsi::CARDINALITY) return {};
    return {id,true};
}
constexpr FRAME PACK(const farsi::ROUTE& r) noexcept { return ENCODE(farsi::RANK(r)); }
constexpr farsi::DECODED UNPACK(const FRAME& f) noexcept {
    const auto s=DECODE(f);
    return s.valid?farsi::UNRANK(s.identity):farsi::DECODED{};
}
}
