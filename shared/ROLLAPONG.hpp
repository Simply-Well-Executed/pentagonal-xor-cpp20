// SPDX-License-Identifier: 0BSD
#pragma once
#include "POLLYLONG.hpp"
namespace ROLLAPONG {
using NUMBER=POLLYLONG::NUMBER;
using XYZ=POLLYLONG::XYZ;
struct RECEIPT { XYZ momentum{}; NUMBER kinetic{},inertia{},rotational{}; bool valid{}; };
inline NUMBER SQUARE(const NUMBER& x){return x*x;}
inline RECEIPT OBSERVE(const NUMBER& m,const XYZ& v,const NUMBER& r,const NUMBER& w){
    if(m.numerator().negative()||m.numerator().is_zero()||r.numerator().negative())return {};
    const NUMBER two{swe::toolong{2}};
    const auto i=m*SQUARE(r);
    return {{m*v.x,m*v.y,m*v.z},m*(SQUARE(v.x)+SQUARE(v.y)+SQUARE(v.z))/two,i,i*SQUARE(w)/two,true};
}
inline RECEIPT OBSERVE(const NUMBER& m,const POLLYLONG::MOTION& s,const NUMBER& q,const NUMBER& r,const NUMBER& w){
    return OBSERVE(m,{POLLYLONG::VELOCITY(s.x,q),POLLYLONG::VELOCITY(s.y,q),POLLYLONG::VELOCITY(s.z,q)},r,w);
}
}
