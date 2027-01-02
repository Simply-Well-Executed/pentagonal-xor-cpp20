/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_JACKET_ZCLINE_R01.hpp"
#include "../../include/NUTMEG_TALON_SAPPHIRE.hpp"
#include "../GLONASS/GLONASS_JEWELAJEWLA.hpp"
namespace SWE::BIOFIZZ::QUASTAR_CRYSTAL_JACKET_R01 {
namespace J=QUASTAR_JACKET_ZCLINE_R01;
namespace S=::pxor::nutmeg::talon_sapphire;
namespace Q=::GLONASS::QUARTZE::JEWELAJEWLA;
using U=J::U;using W=J::W;
inline constexpr U SAPHIRE_TORQ_RGB=0x0F52BAULL;
inline constexpr U TOPAZ_RGB=0xE5A84BULL,RUBY_RGB=0x9B111EULL,QUARTZE_RGB=0xB59B55ULL;
enum class Crystal:U { SAPHIRE=1ULL,TOPAZ=2ULL,RUBY=3ULL,QUARTZE=4ULL };
inline constexpr Crystal founders[4]={Crystal::SAPHIRE,Crystal::TOPAZ,Crystal::RUBY,Crystal::QUARTZE};
// First-party bounded byte-string operations; no Ruby interpreter or Rails.
namespace ruby {
inline constexpr U CAPACITY=64ULL;
struct String {U size{};unsigned char bytes[CAPACITY]{};};
constexpr bool valid(const String& x) noexcept {
 if(x.size>CAPACITY)return false;
 for(U i=x.size;i<CAPACITY;++i)if(x.bytes[i])return false;
 return true;
}
constexpr bool equal(const String& a,const String& b) noexcept {
 if(!valid(a)||!valid(b)||a.size!=b.size)return false;
 for(U i=0ULL;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr bool concat(const String& a,const String& b,String& out) noexcept {
 if(!valid(a)||!valid(b)||b.size>CAPACITY-a.size)return false;
 String r{};r.size=a.size+b.size;
 for(U i=0ULL;i<a.size;++i)r.bytes[i]=a.bytes[i];
 for(U i=0ULL;i<b.size;++i)r.bytes[a.size+i]=b.bytes[i];
 out=r;return true;
}
}
// SAPHIRE is the color/material label. SAPPHIRE is the existing proof API.
// TOPAZ is partial evidence under this specific API, not a separate pass.
struct ProofInput {
 U frame_source{},cycle{},gate_source{},bus_source{},budget{};
 S::L::Gate expected{};S::L::Bus observed{};
};
constexpr S::Receipt proof(const ProofInput& p,U frame,U cycle) noexcept {
 if(!frame||!cycle||p.frame_source!=frame||p.cycle!=cycle||
    !p.gate_source||!p.bus_source||p.gate_source==p.bus_source||p.budget>32ULL)
  return {S::State::REJECTED,0u};
 return S::prove(p.expected.data(),32,p.observed.data(),32,static_cast<unsigned>(p.budget));
}
// QUARTZE index is logical, not package micrometres or a crystal oscillator.
struct Address {U port{},source{};Q::POINT point{};};
struct Request {
 ProofInput link{};
 ruby::String left{},right{};
 Address addresses[J::PORTS]{};
};
struct Witness {
 Request source{};
 S::Receipt sapphire{S::State::HOLD,0u};
 ruby::String label{};
 U indices[J::PORTS]{};
 U historical_rgb{},torq_rgb{};
};
constexpr bool evaluate(const J::Frame& f,const J::Frame& opposite,U observed_source,
 const Request& in,Witness& out) noexcept {
 J::PiPi mirror{};
 if(!J::pipi(f,opposite,observed_source,mirror))return false;
 Witness w{};
 w.sapphire=proof(in.link,f.source,f.cycle);
 if(S::admission(w.sapphire)!=S::Status::PASS||
    !ruby::concat(in.left,in.right,w.label))return false;
 for(U i=0ULL;i<J::PORTS;++i){
  const auto& a=in.addresses[i];Q::POINT back{};
  if(a.port!=f.ports[i].id||!a.source||!Q::INDEX(a.point,w.indices[i])||
     !Q::POINT_AT(w.indices[i],back)||back.x!=a.point.x||back.y!=a.point.y||
     back.z!=a.point.z)return false;
  for(U k=0ULL;k<i;++k)
   if(w.indices[k]==w.indices[i]||in.addresses[k].source==a.source)return false;
 }
 w.historical_rgb=mirror.rgb;w.torq_rgb=SAPHIRE_TORQ_RGB;
 w.source=in;out=w;return true;
}
struct Assembly {J::Integrated quastar{};Witness crystal{};};
constexpr bool bind(const J::B::A::Journal& journal,const J::E::Request& physics,
 const J::PlanqueScope& scope,const J::Frame& f,const J::Frame& opposite,
 U observed_source,const Request& crystals,Assembly& out) noexcept {
 Assembly r{};
 if(!J::bind(journal,physics,scope,f,opposite,observed_source,r.quastar)||
    !evaluate(f,opposite,observed_source,crystals,r.crystal))return false;
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_SEMICONDUCTOR=false,
 COLOR_CALIBRATED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
