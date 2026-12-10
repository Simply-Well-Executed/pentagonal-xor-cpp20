/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_JEWELAJEWLA.hpp"
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::PLATING {
namespace J=::GLONASS::QUARTZE::JEWELAJEWLA;
namespace K=::GLONASS::COOKING11::KITCHEN;
struct SLOT {K::U ingredient{},receipt{};J::POINT point{};};
struct INPUT {K::BINDING binding{};SLOT slots[23]{};unsigned count{};};
struct REPORT {J::U index[23]{};K::STATUS status{K::STATUS::HOLD};};
constexpr REPORT PLACE(const INPUT& x) noexcept {
 REPORT r{};
 if(!K::VALID(x.binding)||!x.count||x.count>23){r.status=K::STATUS::REJECTED;return r;}
 bool missing=false,bad=false;
 for(unsigned i=0;i<x.count;++i){
  const auto& s=x.slots[i];
  if(!s.ingredient||!J::INDEX(s.point,r.index[i])){bad=true;continue;}
  if(!s.receipt)missing=true;
  J::POINT p{};if(!J::POINT_AT(r.index[i],p)||p.x!=s.point.x||p.y!=s.point.y||p.z!=s.point.z)bad=true;
  for(unsigned j=0;j<i;++j)if(s.ingredient==x.slots[j].ingredient||
   (s.receipt&&s.receipt==x.slots[j].receipt)||r.index[i]==r.index[j])bad=true;
 }
 r.status=bad?K::STATUS::REJECTED:missing?K::STATUS::HOLD:K::STATUS::PASS;return r;
}
constexpr bool FIXTURES() noexcept {
 INPUT x{};x.binding={1,1,1,1};x.count=2;x.slots[0]={1,11,{0,0,0}};x.slots[1]={2,12,{1,0,0}};
 auto r=PLACE(x);if(r.status!=K::STATUS::PASS||r.index[0]!=0||r.index[1]!=1)return false;
 x.slots[1].receipt=0;if(PLACE(x).status!=K::STATUS::HOLD)return false;
 x.slots[1].point={0,0,0};if(PLACE(x).status!=K::STATUS::REJECTED)return false;
 return true;
}
static_assert(FIXTURES());
inline constexpr bool RELEASE_HOLD=true;
}
