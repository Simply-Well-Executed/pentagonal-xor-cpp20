// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
namespace PRINTEXAS::GOLDILOCKS::TRAVERSAL {
// Logical coordinates only. At most 128 coordinates per call; no nested
// payload allocation, dispatch, FIFO expansion or implicit custody.
struct CURSOR {LEVEL level{};unsigned first{},next{},end{};};
struct BATCH {LEVEL level{};unsigned first{},count{};Vec9a coordinates[ROOMS]{};};
constexpr bool valid(const CURSOR& c) noexcept {
 const unsigned cap=capacity(c.level);
 return cap&&c.first<=c.next&&c.next<=c.end&&c.end<=cap;
}
constexpr bool start(LEVEL level,unsigned first,unsigned end,CURSOR& out) noexcept {
 CURSOR c{level,first,first,end};
 if(!valid(c))return false;out=c;return true;
}
constexpr STATUS step(CURSOR& c,unsigned requested,BATCH& out) noexcept {
 if(!valid(c)||!requested||requested>ROOMS)return STATUS::CONTRADICTED;
 if(c.next==c.end)return STATUS::EMPTY;
 BATCH b{};b.level=c.level;b.first=c.next;
 const unsigned remaining=c.end-c.next;
 b.count=requested<remaining?requested:remaining;
 for(unsigned i=0;i<b.count;++i)
  if(!coordinate(c.level,c.next+i,b.coordinates[i]))return STATUS::CONTRADICTED;
 c.next+=b.count;out=b;return STATUS::ACCEPTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
