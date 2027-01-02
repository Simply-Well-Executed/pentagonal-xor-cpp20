/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_KITCHEN.hpp"
namespace GLONASS::COOKING11::LASAGNA {
namespace K=::GLONASS::COOKING11::KITCHEN;
struct LEG {K::BINDING binding{};K::U from{},to{},receipt{};K::LAYER layer{};K::WITNESS state{};};
struct ROUTE {K::BINDING binding{};LEG leg[7]{};};
constexpr K::STATUS VERIFY(const ROUTE& r) noexcept {
 if(!K::VALID(r.binding))return K::STATUS::REJECTED;
 bool missing=false,bad=false;
 for(unsigned i=0;i<7;++i){
  const auto& x=r.leg[i];
  if(x.state==K::WITNESS::MISSING){missing=true;continue;}
  if(x.state!=K::WITNESS::VERIFIED||!K::SAME(x.binding,r.binding)||
     static_cast<unsigned>(x.layer)!=i+1||!x.from||!x.to||!x.receipt||x.from==x.to)bad=true;
  if(i&&r.leg[i-1].state==K::WITNESS::VERIFIED&&r.leg[i-1].to!=x.from)bad=true;
  for(unsigned j=0;j<i;++j)if(r.leg[j].state==K::WITNESS::VERIFIED&&r.leg[j].receipt==x.receipt)bad=true;
 }
 return bad?K::STATUS::REJECTED:missing?K::STATUS::HOLD:K::STATUS::PASS;
}
constexpr bool FIXTURES() noexcept {
 ROUTE r{};r.binding={1,1,1,1};
 for(unsigned i=0;i<7;++i)r.leg[i]={r.binding,i+1,i+2,i+11,static_cast<K::LAYER>(i+1),K::WITNESS::VERIFIED};
 if(VERIFY(r)!=K::STATUS::PASS)return false;
 r.leg[0].state=K::WITNESS::MISSING;if(VERIFY(r)!=K::STATUS::HOLD)return false;
 r.leg[5].from=99;return VERIFY(r)==K::STATUS::REJECTED;
}
static_assert(FIXTURES());
// New OSI receipt sidecar; original legal LASAGNA is not repurposed.
inline constexpr bool RELEASE_HOLD=true;
}
