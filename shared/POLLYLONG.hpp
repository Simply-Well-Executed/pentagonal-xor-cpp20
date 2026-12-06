// SPDX-License-Identifier: 0BSD
#pragma once
#include "EXACTTOOLONG.hpp"
namespace POLLYLONG {
using NUMBER=EXACTTOOLONG::T::NUMBER;
struct POLYNOMIAL { NUMBER a,b,c; };
inline NUMBER EVALUATE(const POLYNOMIAL& p,const NUMBER& q) {
    return (p.a*q+p.b)*q+p.c;
}
inline NUMBER VELOCITY(const POLYNOMIAL& p,const NUMBER& q) {
    return (p.a+p.a)*q+p.b;
}
inline NUMBER ACCELERATION(const POLYNOMIAL& p) {return p.a+p.a;}
struct XYZ { NUMBER x,y,z; };
struct MOTION { POLYNOMIAL x,y,z; };
inline XYZ MOVE(const MOTION& m,const NUMBER& q) {
    return {EVALUATE(m.x,q),EVALUATE(m.y,q),EVALUATE(m.z,q)};
}
enum class STATUS { HOLD, EXACT, INCONSISTENT, UNDERDETERMINED };
struct RESULT { NUMBER z{}; STATUS status=STATUS::HOLD; };
// Reverse fold: ax*x + ay*y + az*z = E(q).
inline RESULT REVERSE(const NUMBER& ax,const NUMBER& ay,const NUMBER& az,
                      const NUMBER& x,const NUMBER& y,const POLYNOMIAL& e,const NUMBER& q) {
    const auto r=EVALUATE(e,q)-ax*x-ay*y;
    if(az.numerator().is_zero())return {{},r.numerator().is_zero()?STATUS::UNDERDETERMINED:STATUS::INCONSISTENT};
    return {r/az,STATUS::EXACT};
}
inline NUMBER DISCRIMINANT(const POLYNOMIAL& p) {
    const NUMBER four{swe::toolong{4}};
    return p.b*p.b-four*p.a*p.c;
}
}
namespace FINPNP {
// Qualification of a supplied witness is not a search algorithm.
inline bool RECONCILE(const POLLYLONG::RESULT& r,const POLLYLONG::NUMBER& expected) {
    return r.status==POLLYLONG::STATUS::EXACT&&r.z==expected;
}
}
