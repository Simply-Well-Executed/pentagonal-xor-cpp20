/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_REDUCTION_CUSTODY_HPP
#define SWE_REDUCTION_CUSTODY_HPP
#include "quotient_custody.hpp"
#include "nullrpc.hpp"
namespace swe::reduction_custody {
using U64=unsigned long long;
namespace Q=swe::quotient_custody;
struct CORE { U64 numerator{},denominator{},scale{}; };
constexpr bool VALID(CORE c) noexcept {
    return c.denominator && c.scale && c.numerator<=~0ULL/c.scale &&
           c.denominator<=~0ULL/c.scale;
}
constexpr bool VERIFY(CORE c,U64 a,U64 b) noexcept {
    return VALID(c)&&c.numerator*c.scale==a&&c.denominator*c.scale==b;
}
struct WITNESS { Q::WITNESS quotient{}; CORE core{}; bool reconstructed{}; };
constexpr WITNESS INSPECT(Q::SOURCE source) noexcept {
    WITNESS w{}; w.quotient=Q::INSPECT(source);
    if(w.quotient.state!=Q::STATE::VALID) return w;
    const auto r=w.quotient.reduced;
    if(!r.c) return w;
    w.core={r.a,r.c,source.denominator/r.c};
    w.reconstructed=VERIFY(w.core,source.numerator,source.denominator);
    return w;
}
static_assert(VERIFY({3,2,5},15,10));
static_assert(!VERIFY({3,2,5},30,20));
static_assert(!VALID({3,0,5}));
static_assert(!VALID({3,2,0}));
static_assert(!VALID({~0ULL,2,2}));
static_assert(INSPECT({15,10,true}).reconstructed);
static_assert(INSPECT({15,10,true}).core.scale==5);
static_assert(INSPECT({0,5,true}).core.scale==5);
static_assert(INSPECT({0,5,true}).reconstructed);
static_assert(!INSPECT({}).reconstructed);
static_assert(!INSPECT({5,0,true}).reconstructed);
struct ORG final {};
struct INT final { static constexpr bool VERIFY() noexcept {
    return INSPECT({15,10,true}).reconstructed && !INSPECT({0,0,true}).reconstructed;
} };
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
}
#endif
