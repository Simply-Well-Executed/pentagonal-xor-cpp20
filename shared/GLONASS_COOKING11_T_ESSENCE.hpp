/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_T_DOMAIN.hpp"
namespace GLONASS::COOKING11::T {
class ESSENCE {
 J::RECORD source_{};
public:
 constexpr explicit ESSENCE(const J::RECORD& r) noexcept:source_(r){}
 constexpr const J::RECORD& COREAO() const noexcept{return source_;}
 constexpr bool VALID() const noexcept{return J::VALID(source_);}
};
constexpr bool ZIPPER(STATE& out,const ESSENCE& e,K::BINDING b,G::CLOCK start) noexcept {
 return BEGIN(out,b,e.COREAO(),start);
}
constexpr bool UNZIPPER(STATE& out,const ESSENCE& e,K::BINDING b) noexcept {
 return STEP(out,e.COREAO(),b);
}
constexpr bool REZIPPER(STATE& out,const ESSENCE& e,K::BINDING b) noexcept {
 return out.seam>0&&SEEK(out,e.COREAO(),b,out.seam-1);
}
constexpr bool SUPERPINE(STATE& out,const ESSENCE& e,K::BINDING b) noexcept {
 return SEEK(out,e.COREAO(),b,MID);
}
namespace FUDGEMEAL {
using U=J::U64;
// Fixed canonical little-endian envelope: version 8, binding 32,
// origin and current clock 13 each, seam 4, wire length 4, I wire 195.
inline constexpr U VERSION=1;
inline constexpr unsigned SIZE=269;
struct WRAPPER {J::U8 bytes[SIZE]{};};
constexpr void PUT(WRAPPER& w,unsigned& p,U v,unsigned n) noexcept {
 if(n>8||p>SIZE||n>SIZE-p)return;
 for(unsigned i=0;i<n;++i){w.bytes[p++]=static_cast<J::U8>(v&255);v>>=8;}
}
constexpr U GET(const WRAPPER& w,unsigned& p,unsigned n) noexcept {
 if(n>8||p>SIZE||n>SIZE-p)return 0;
 U v=0;for(unsigned i=0;i<n;++i)v|=U(w.bytes[p++])<<(8*i);return v;
}
constexpr void CLOCK_PUT(WRAPPER& w,unsigned& p,G::CLOCK c) noexcept {
 PUT(w,p,c.tick,8);PUT(w,p,c.tock,4);PUT(w,p,c.forward?1:0,1);
}
constexpr bool CLOCK_GET(const WRAPPER& w,unsigned& p,G::CLOCK& c) noexcept {
 c.tick=GET(w,p,8);const auto t=GET(w,p,4),f=GET(w,p,1);
 if(t>=100||f>1)return false;
 c.tock=static_cast<unsigned>(t);c.forward=f==1;return true;
}
constexpr bool WRAP(WRAPPER& out,const STATE& s,const ESSENCE& e,K::BINDING b) noexcept {
 CHECKPOINT c{};if(!SAVE(s,e.COREAO(),b,c)||c.wire.length!=M::SPARSE::CAPACITY)return false;
 WRAPPER w{};unsigned p=0;PUT(w,p,VERSION,8);
 PUT(w,p,b.recipe,8);PUT(w,p,b.revision,8);PUT(w,p,b.protocol,8);PUT(w,p,b.run,8);
 CLOCK_PUT(w,p,c.origin);CLOCK_PUT(w,p,c.clock);PUT(w,p,c.seam,4);PUT(w,p,c.wire.length,4);
 for(auto byte:c.wire.bytes)PUT(w,p,byte,1);
 if(p!=SIZE)return false;out=w;return true;
}
constexpr K::STATUS REVEAL(STATE& out,const WRAPPER& w,const ESSENCE& e,
 K::BINDING b,G::CLOCK origin,const J::EVIDENCE& evidence) noexcept {
 unsigned p=0;if(GET(w,p,8)!=VERSION)return K::STATUS::REJECTED;
 CHECKPOINT c{};c.binding={GET(w,p,8),GET(w,p,8),GET(w,p,8),GET(w,p,8)};
 if(!CLOCK_GET(w,p,c.origin)||!CLOCK_GET(w,p,c.clock))return K::STATUS::REJECTED;
 const auto seam=GET(w,p,4),length=GET(w,p,4);
 if(seam!=MID||length!=M::SPARSE::CAPACITY)return K::STATUS::REJECTED;
 c.seam=static_cast<unsigned>(seam);c.wire.length=static_cast<unsigned>(length);
 for(auto& byte:c.wire.bytes)byte=static_cast<J::U8>(GET(w,p,1));
 if(p!=SIZE)return K::STATUS::REJECTED;
 return RESTORE(out,c,e.COREAO(),b,origin,evidence);
}
static_assert(SIZE==8+32+26+4+4+M::SPARSE::CAPACITY);
}
// Structural observation receipt; identity tags are not authentication.
struct ORBIT {K::BINDING binding{};unsigned laboratory{};J::U64 witness{};J::WITNESS evidence{};};
constexpr J::STATUS RECONCILE(const ESSENCE& e,K::BINDING b,const ORBIT (&orbit)[9]) noexcept {
 if(!e.VALID()||!K::VALID(b)||!J::SAME(e.COREAO().custody,{b.recipe,b.revision,b.protocol}))return J::STATUS::REJECTED;
 bool missing=false;
 for(unsigned i=0;i<9;++i){
  const auto& o=orbit[i];
  if(o.evidence==J::WITNESS::MISSING){missing=true;continue;}
  if(o.evidence!=J::WITNESS::VERIFIED||!K::SAME(o.binding,b)||o.laboratory!=i||!o.witness)return J::STATUS::REJECTED;
  for(unsigned j=0;j<i;++j)if(orbit[j].evidence==J::WITNESS::VERIFIED&&orbit[j].witness==o.witness)return J::STATUS::REJECTED;
 }
 return missing?J::STATUS::HOLD:J::STATUS::PASS;
}
}
