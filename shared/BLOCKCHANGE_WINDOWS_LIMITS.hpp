// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGETABLE.hpp"
namespace GLONASS::BLOCKCHANGE::WINDOWS_LIMITS {
// Fixed project design constraint; not a Windows host capacity query.
inline constexpr U PAGE_BYTES=4096ULL;
inline constexpr U PAGEFILE_BYTES=4294967296ULL;
inline constexpr U PAGE_COUNT=1048576ULL;
inline constexpr U ALLOCATION_GRANULARITY=65536ULL;
static_assert(PAGE_COUNT*PAGE_BYTES==PAGEFILE_BYTES);
constexpr bool page_extent(U bytes,U& out) noexcept {
 if(bytes>PAGEFILE_BYTES)return false;
 const U rem=bytes%PAGE_BYTES;
 out=rem?bytes+PAGE_BYTES-rem:bytes;return true;
}
constexpr bool within(U offset,U length) noexcept {
 return offset%PAGE_BYTES==0&&length&&length%PAGE_BYTES==0&&
 offset<=PAGEFILE_BYTES&&length<=PAGEFILE_BYTES-offset;
}
static_assert(within(0,PAGE_BYTES));
static_assert(within(PAGEFILE_BYTES-PAGE_BYTES,PAGE_BYTES));
static_assert(!within(PAGEFILE_BYTES,PAGE_BYTES));
inline constexpr bool RELEASE_HOLD=true;
}
