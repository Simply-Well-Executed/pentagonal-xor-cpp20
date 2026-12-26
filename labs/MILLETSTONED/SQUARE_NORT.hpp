#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned {
struct Fraction { long long n,d; };
constexpr bool fraction_valid(Fraction f) {
 return f.n>=-1000000000LL && f.n<=1000000000LL && f.d>0 && f.d<=1000000000LL;
}
constexpr bool square_nort(Fraction f,Fraction& out) {
 if(!fraction_valid(f)) return false;
 out={f.n*f.n,f.d*f.d}; return true;
}
}
