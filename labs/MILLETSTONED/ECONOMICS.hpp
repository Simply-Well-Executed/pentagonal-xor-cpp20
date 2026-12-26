#pragma once
// SPDX-License-Identifier: 0BSD
#include "SQUARE_NORT.hpp"
namespace milletstoned {
enum class Allocation { medium=3, large=4, small=9 };
constexpr bool portion(long long total,Allocation kind,Fraction& out) {
 const auto n=static_cast<long long>(kind);
 if(total<0||total>1000000000LL||(n!=3&&n!=4&&n!=9)) return false;
 out={total,n}; return true;
}
}
