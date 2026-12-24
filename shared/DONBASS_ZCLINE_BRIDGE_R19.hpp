/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_SLIPSLIDINGLONGA_SPHERE_R18.hpp"
// Logical cable routing, not physical bridge mechanics or biology.
namespace SWE::DONBASS::BUF33::ZCLINE_R19 {
namespace P=::SWE::DONBASS::BUF33::SPHERE_R18;
struct TWIST { unsigned first{},second{},route_label{}; };
struct SIDE { TWIST twist{};unsigned z_first{},z_second{},anchor{}; };
struct BRIDGE { SIDE first{},mirrored{}; };
inline constexpr SIDE FIRST{{1,4,1},2,5,3};
// Side reflection exchanges the two anchor roles; the partner map still
// fixes each anchor independently. Never replace self-pairing with 3<->9.
constexpr unsigned other_anchor(unsigned a) noexcept {
 return a==3?9:a==9?3:0;
}
constexpr SIDE mirror(SIDE s) noexcept {
 return {{P::partner(s.twist.first),P::partner(s.twist.second),
 P::partner(s.twist.route_label)},P::partner(s.z_first),P::partner(s.z_second),
 other_anchor(s.anchor)};
}
constexpr bool same(SIDE a,SIDE b) noexcept {
 return a.twist.first==b.twist.first&&a.twist.second==b.twist.second&&
 a.twist.route_label==b.twist.route_label&&a.z_first==b.z_first&&
 a.z_second==b.z_second&&a.anchor==b.anchor;
}
inline constexpr BRIDGE ROUTE{FIRST,mirror(FIRST)};
constexpr bool valid(BRIDGE b) noexcept {
 // The label of the twisted output is not a new or merged source identity.
 if(!same(b.first,FIRST)||!same(b.mirrored,mirror(b.first))||
 !same(mirror(b.mirrored),b.first))return false;
 if(P::partner(b.first.anchor)!=b.first.anchor||
 P::partner(b.mirrored.anchor)!=b.mirrored.anchor)return false;
 const unsigned sources[10]={b.first.twist.first,b.first.twist.second,
 b.first.z_first,b.first.z_second,b.first.anchor,b.mirrored.twist.first,
 b.mirrored.twist.second,b.mirrored.z_first,b.mirrored.z_second,b.mirrored.anchor};
 unsigned seen=0;
 for(unsigned id:sources){
  if(id<1||id>10)return false;
  const unsigned bit=1u<<(id-1);
  if(seen&bit)return false;
  seen|=bit;
 }
 return seen==1023u;
}
static_assert(valid(ROUTE));
static_assert(ROUTE.mirrored.twist.first==7&&ROUTE.mirrored.twist.second==10&&
 ROUTE.mirrored.twist.route_label==7&&ROUTE.mirrored.z_first==8&&
 ROUTE.mirrored.z_second==6&&ROUTE.mirrored.anchor==9);
constexpr bool negative_fixture() noexcept {
 auto b=ROUTE;b.mirrored.anchor=3;if(valid(b))return false;
 b=ROUTE;b.first.twist.route_label=4;if(valid(b))return false;
 b=ROUTE;b.first.z_second=2;if(valid(b))return false;
 b=ROUTE;b.mirrored.z_first=6;b.mirrored.z_second=8;if(valid(b))return false;
 return true;
}
static_assert(negative_fixture());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
