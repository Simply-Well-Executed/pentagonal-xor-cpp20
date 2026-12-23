// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
namespace PRINTEXAS::GOLDILOCKS::HOPSCOTCH {
// Logical preparation order for exactly one full FLAT (128 records).
// No allocation, extra queue, dispatch authority, RF or timing claim.
// D/E/F/G are independent logical cells, not prior serial stages.
static_assert(ROOMS==128);
inline constexpr unsigned PARTITIONS=8,PER_PARTITION=16,CELLS=4;
enum class CELL:unsigned {D=0,E=1,F=2,G=3};
struct ROUTE {CELL cell{};unsigned partition{},offset{},source{};};
constexpr unsigned permutation(unsigned i) noexcept {return (3u*i)%PARTITIONS;}
constexpr bool plan(unsigned schedule,ROUTE& out) noexcept {
 if(schedule>=ROOMS)return false;
 const unsigned slot=schedule/PER_PARTITION;
 const unsigned p=permutation(slot),off=schedule%PER_PARTITION;
 out={static_cast<CELL>(slot%CELLS),p,off,p*PER_PARTITION+off};return true;
}
constexpr bool reverse(const ROUTE& r,unsigned& schedule) noexcept {
 if(r.partition>=PARTITIONS||r.offset>=PER_PARTITION||
    r.source>=ROOMS||r.source!=r.partition*PER_PARTITION+r.offset)return false;
 const unsigned slot=permutation(r.partition);
 if(static_cast<unsigned>(r.cell)!=slot%CELLS)return false;
 schedule=slot*PER_PARTITION+r.offset;return true;
}
constexpr bool from_source(unsigned source,ROUTE& out) noexcept {
 if(source>=ROOMS)return false;
 const unsigned slot=permutation(source/PER_PARTITION);
 return plan(slot*PER_PARTITION+source%PER_PARTITION,out);
}
// Retirement still uses canonical source ordinal, never schedule order.
// A logical source ordinal is not a durable FIFO serial or terminal receipt.
inline constexpr bool RELEASE_HOLD=true;
}
