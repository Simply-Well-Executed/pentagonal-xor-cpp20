/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once

#include "FARSI.hpp"
#include "BURNEDRATEBITS.hpp"
namespace swe::symbols {
// Canonical six-byte little-endian transport; unused bits must be zero.
inline constexpr unsigned WIRE_BYTES=burnedratebits::ROUTE_BYTES;
inline constexpr unsigned RESERVED_MASK=0xC0u;
static_assert(WIRE_BYTES==6u);
// FRAME is an in-memory result, never a wire object: bool and padding
// are not serialized. Only bytes[0..WIRE_BYTES-1] are canonical.
struct FRAME { farsi::BYTE bytes[WIRE_BYTES]{}; bool valid{}; };
constexpr FRAME ENCODE(farsi::SYMBOL s) noexcept {
    if(!s.valid||s.identity>=farsi::CARDINALITY) return {};
    FRAME f{};f.valid=true;
    for(unsigned i=0;i<WIRE_BYTES;++i)
        f.bytes[i]=static_cast<farsi::BYTE>((s.identity>>(8u*i))&255u);
    return f;
}
constexpr farsi::SYMBOL DECODE(const FRAME& f) noexcept {
    if(!f.valid||(f.bytes[WIRE_BYTES-1u]&RESERVED_MASK)) return {};
    farsi::WORD id=0;
    for(unsigned i=0;i<WIRE_BYTES;++i) id|=static_cast<farsi::WORD>(f.bytes[i])<<(8u*i);
    if(id>=farsi::CARDINALITY) return {};
    return {id,true};
}
// A caller must supply readable/writable storage of the declared size.
// Exact-size checks precede any access. Failed writes leave output intact.
constexpr farsi::SYMBOL READ(const farsi::BYTE* data,unsigned length) noexcept {
    if(!data||length!=WIRE_BYTES) return {};
    FRAME f{};f.valid=true;
    for(unsigned i=0;i<WIRE_BYTES;++i) f.bytes[i]=data[i];
    return DECODE(f);
}
constexpr bool WRITE(farsi::SYMBOL s,farsi::BYTE* data,unsigned length) noexcept {
    if(!data||length!=WIRE_BYTES) return false;
    const auto f=ENCODE(s);
    if(!f.valid) return false;
    for(unsigned i=0;i<WIRE_BYTES;++i) data[i]=f.bytes[i];
    return true;
}
constexpr FRAME PACK(const farsi::ROUTE& r) noexcept { return ENCODE(farsi::RANK(r)); }
constexpr farsi::DECODED UNPACK(const FRAME& f) noexcept {
    const auto s=DECODE(f);
    return s.valid?farsi::UNRANK(s.identity):farsi::DECODED{};
}
}
