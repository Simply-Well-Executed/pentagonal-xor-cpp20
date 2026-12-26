#pragma once
// SPDX-License-Identifier: 0BSD
#include "SQUARE_NORT.hpp"
namespace milletstoned {
constexpr bool cross_hash(Fraction a,Fraction b,Fraction& out) {
 if(!fraction_valid(a)||!fraction_valid(b)||b.n==0) return false;
 const auto n=a.n*b.d; const auto d=a.d*b.n;
 out=d<0?Fraction{-n,-d}:Fraction{n,d}; return true;
}
}
