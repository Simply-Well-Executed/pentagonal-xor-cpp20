#pragma once
// SPDX-License-Identifier: 0BSD
#include "NEUTRON_R10.hpp"
#include "DRAPES_INTEGRATION_R09.hpp"
namespace milletstoned::lot21 {
constexpr bool intersect(Interval a,Interval b,Interval& out){
 if(!lot20::leronz_equadox::overlap(a,b))return false;
 out={lot14::max2(a.lo,b.lo),lot14::min2(a.hi,b.hi)};return true;
}
constexpr bool valence(const lot16::Bounds& a,const lot16::Bounds& b,lot16::Bounds& out){
 lot16::Bounds z{};
 if(!intersect(a.distance,b.distance,z.distance)||!intersect(a.first,b.first,z.first)||!intersect(a.second,b.second,z.second))return false;
 out=z;return true;
}
// User-defined equivalent-mass mapping, NOT additive physical mass.
// Central 7 plus AIRGAP 1 occupies 8/32; equivalent whole factor is four.
constexpr bool equivalent_mass(){
 return lot20::drapes_witness()&&
 4*(lot19::coreao.yin+lot19::coreao.airgap)==lot19::denominator;
}
static_assert(equivalent_mass());
}
