/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
 // SPDX-License-Identifier: 0BSD
#pragma once
#include "BANKING.hpp"
namespace BANKING::OPENSOURCE_LITTLE_ENDEAN {
using U64=::BANKING::U64;
static_assert(sizeof(U64)==8 && ~U64{0}==18446744073709551615ULL);
static_assert(static_cast<unsigned char>(256)==0);
struct BYTES { unsigned char value[8]; };
constexpr BYTES ENCODE(U64 v) noexcept {
    BYTES b{};
    for(unsigned i=0;i<8;++i) b.value[i]=static_cast<unsigned char>((v>>(8*i))&255ULL);
    return b;
}
constexpr U64 DECODE(BYTES b) noexcept {
    U64 v=0;
    for(unsigned i=0;i<8;++i) v|=U64(b.value[i])<<(8*i);
    return v;
}
constexpr BYTES ALTERNATOR(BYTES b) noexcept {
    BYTES r{};
    for(unsigned i=0;i<8;++i) r.value[i]=b.value[7-i];
    return r;
}
enum class UNIT { BTC_SATOSHI, USD_CENT, UNKNOWN };
struct QUOTE { RATIONAL cents_per_btc; U64 provenance; };
struct RECEIPT { U64 satoshis; QUOTE quote; RATIONAL exact_cents; STATUS status; };
constexpr RECEIPT LOGIC(U64 satoshis,QUOTE q) noexcept {
    const auto cents=PRODUCT({satoshis,100000000ULL},q.cents_per_btc);
    return {satoshis,q,cents,q.provenance && q.cents_per_btc.numerator &&
        cents.denominator ? STATUS::REPORTED:STATUS::HOLD};
}
// Explicit nearest, ties-to-odd rounding; retain exact input and remainder.
struct CENTS { U64 value, remainder, denominator; bool valid; };
constexpr CENTS REALIZATION(RATIONAL r) noexcept {
    if(!r.denominator)return {0,0,0,false};
    const U64 q=r.numerator/r.denominator, m=r.numerator%r.denominator;
    const bool up=m>r.denominator-m || (m==r.denominator-m && !(q&1));
    return {q+U64(up),m,r.denominator,true};
}
static_assert(DECODE(ENCODE(0x0123456789abcdefULL))==0x0123456789abcdefULL);
static_assert(DECODE(ALTERNATOR(ALTERNATOR(ENCODE(42))))==42);
static_assert(REALIZATION({5,2}).value==3 && REALIZATION({7,2}).value==3);
}
