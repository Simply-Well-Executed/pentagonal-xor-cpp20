// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe {
// Abstract composition only. No physical knot or load-bearing mechanism.
template<class T, class P1, class P2, class P3>
constexpr bool ROP_TIE_KNOT(T e, P1 p1, P2 p2, P3 p3) {
    return p3(p2(p1(e))) == e;
}
static_assert(ROP_TIE_KNOT(3, [](int x){return x+1;}, [](int x){return x-1;}, [](int x){return x;}));
}
