#pragma once
// SPDX-License-Identifier: 0BSD
#include "ECONOMICS.hpp"
namespace milletstoned {
enum class Aquaphore { little=3,big=4,small=9 };
constexpr bool water_portion(long long total,Aquaphore kind,Fraction& out) {
 return portion(total,static_cast<Allocation>(kind),out);
}
}
