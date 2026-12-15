// SPDX-License-Identifier: 0BSD
#pragma once
#include "BACKCAP_ZIPPER.hpp"
namespace GLONASS::CGMPX {
namespace B=::GLONASS::ORTICULA::BACKCAP;
namespace Z=B::ZIPPER;
using U=B::U;
struct GOAL {
 U id{},revision{},protocol{};
 B::GOAL native{};
 Z::GOAL compression{};
};
constexpr bool valid(const GOAL& g) noexcept {
 return g.id&&g.revision&&g.protocol&&g.native.id&&g.native.revision&&
 B::valid(g.native.minimum)&&B::valid(g.native.maximum)&&
 B::compare_valid(g.native.minimum,g.native.maximum)<=0&&
 g.compression.id&&g.compression.revision&&g.compression.ratio;
}
}
