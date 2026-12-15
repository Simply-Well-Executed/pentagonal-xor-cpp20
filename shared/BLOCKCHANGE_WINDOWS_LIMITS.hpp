// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGETABLE.hpp"
namespace GLONASS::BLOCKCHANGE::WINDOWS_LIMITS {
inline constexpr U KiB=1024, MiB=1024*KiB, GiB=1024*MiB;
inline constexpr U PAGE_BYTES=4*KiB, ALLOCATION_GRANULARITY=64*KiB;
// Windows x64 reference profile; actual host values require native observation.
// Application backing store policy, not an OS pagefile size guarantee.
constexpr bool page_extent(U bytes,U& out) noexcept {
 const U rem=bytes%PAGE_BYTES;
 if(rem&&bytes>~U(0)-(PAGE_BYTES-rem))return false;
 out=rem?bytes+PAGE_BYTES-rem:bytes;return true;
}
constexpr bool budget(U ram,U volume,U available,U& out) noexcept {
 if(!ram||!volume||available>volume||ram>~U(0)/3)return false;
 const U three=3*ram;
 U cap=three>4*GiB?three:4*GiB;
 if(cap>volume/8)cap=volume/8;
 if(cap>available)cap=available;
 out=cap-cap%PAGE_BYTES;return true;
}
constexpr bool within(U offset,U length,U cap) noexcept {
 return offset%PAGE_BYTES==0&&length&&length%PAGE_BYTES==0&&offset<=cap&&length<=cap-offset;
}
static_assert(within(0,PAGE_BYTES,PAGE_BYTES));
static_assert(!within(PAGE_BYTES,PAGE_BYTES,PAGE_BYTES));
inline constexpr bool RELEASE_HOLD=true;
}
