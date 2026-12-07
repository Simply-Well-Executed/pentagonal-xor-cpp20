// SPDX-License-Identifier: 0BSD
#pragma once
#include "LIKEGETSLIKE.hpp"
namespace COOKBOOK_QUALIFIED {
using LIKEGETSLIKE::Polarity;
enum class Direction : unsigned char { north,north_east,east,south_east,south,south_west,west,forward_up,reverse_down,uzumaki };
struct Recipe { Direction direction; Polarity tx,rx; unsigned tx_folds,rx_folds,observer; };
constexpr bool eligible(Recipe r) noexcept {
 const unsigned d=static_cast<unsigned>(r.direction);
 return d<10 && r.observer==(d==9?32u:23u) &&
 LIKEGETSLIKE::polar_reaches(r.tx,2,1,1000,r.tx_folds) &&
 LIKEGETSLIKE::polar_reaches(r.rx,2,1,1000,r.rx_folds);
}
struct Registry { Recipe entries[160]; unsigned count; bool valid; };
constexpr Registry generate() noexcept {
 Registry a{};
 for(unsigned d=0;d<10;++d)
 for(unsigned t=0;t<2;++t)
 for(unsigned r=0;r<2;++r)
 for(unsigned f=0;f<3;++f)
 for(unsigned g=0;g<3;++g) {
  const Recipe x{static_cast<Direction>(d),static_cast<Polarity>(t),
   static_cast<Polarity>(r),f,g,d==9?32u:23u};
  if(eligible(x)) {
   if(a.count>=160) return {};
   a.entries[a.count++]=x;
  }
 }
 a.valid=a.count==160;
 return a;
}
inline constexpr auto active=generate();
static_assert(active.valid && active.count==160);
static_assert(!eligible({Direction::north,Polarity::yin_left,Polarity::yang_right,1,2,23}));
static_assert(eligible({Direction::uzumaki,Polarity::yin_left,Polarity::yang_right,2,0,32}));
// Frozen scenario: lambda=2, YANG=1, both costs=1000, folds 0..2.
// Eligibility is reach-only; actual return custody must still pass.
// VISTA32 is an orientation label, not an implemented observer.
// Other 200 configurations excluded from this active registry, not erased.
// Native MSVC validation pending.
}
