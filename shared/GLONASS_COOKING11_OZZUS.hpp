/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_COOKING11_GREATFATHER.hpp"
#include "GLONASS_COOKING11_MEMORY.hpp"
namespace GLONASS::COOKING11::OZZUS {
namespace G=::GLONASS::COOKING11::GREATFATHER;
namespace K=G::K;
namespace M=::GLONASS::MEMORYGON;
namespace J=M::J;
inline constexpr unsigned N=M::N,MID=N/2;
inline constexpr unsigned FACES=5,VERTICES=5,EDGES=8;
static_assert(N==113&&MID==56&&VERTICES-EDGES+FACES==2);
inline constexpr bool RELEASE_HOLD=true;
struct STATE {
 K::BINDING binding{}; G::CLOCK origin{},clock{};
 M::BYTES zipped{},opened{};unsigned seam{};
};
constexpr bool SAME_CLOCK(G::CLOCK a,G::CLOCK b) noexcept {
 return a.tick==b.tick&&a.tock==b.tock&&a.forward==b.forward;
}
constexpr bool ELAPSED(const STATE& s) noexcept {
 if(s.seam>N||s.origin.tock>=100)return false;
 auto c=s.origin;
 for(unsigned i=0;i<s.seam;++i)if(!G::ADVANCE(c))return false;
 return SAME_CLOCK(c,s.clock);
}
constexpr bool VERIFY(const STATE& s,const J::RECORD& expected,K::BINDING b) noexcept {
 if(!K::VALID(b)||!K::SAME(s.binding,b)||!ELAPSED(s))return false;
 if(!J::SAME(expected.custody,{b.recipe,b.revision,b.protocol}))return false;
 const auto e=J::ENCODE(expected);if(e.status!=J::STATUS::PASS)return false;
 const auto map=M::CALCI();if(!M::TELOMARE(map))return false;
 for(unsigned i=0;i<N;++i){
  const auto p=map.source_at[i];
  if(s.zipped.data[i]!=e.bytes.data[p])return false;
  if(s.opened.data[p]!=(i>=N-s.seam?e.bytes.data[p]:0))return false;
 }
 return true;
}
constexpr bool BEGIN(STATE& out,K::BINDING b,const J::RECORD& source,G::CLOCK start) noexcept {
 STATE s{};s.binding=b;s.origin=s.clock=start;
 const auto e=J::ENCODE(source);if(e.status!=J::STATUS::PASS)return false;
 const auto map=M::CALCI();
 for(unsigned i=0;i<N;++i)s.zipped.data[i]=e.bytes.data[map.source_at[i]];
 if(!VERIFY(s,source,b))return false;
 out=s;return true;
}
// A reverse fold advances logical time. Rezip is checkpoint reconstruction,
// not a physical clock reversal or undo of external effects.
constexpr bool STEP(STATE& s,const J::RECORD& expected,K::BINDING b) noexcept {
 if(!VERIFY(s,expected,b)||s.seam>=N)return false;
 auto next=s;if(!G::ADVANCE(next.clock))return false;
 const auto i=N-1-next.seam;
 next.opened.data[M::CALCI().source_at[i]]=next.zipped.data[i];++next.seam;
 if(!VERIFY(next,expected,b))return false;
 s=next;return true;
}
constexpr bool SEEK(STATE& s,const J::RECORD& expected,K::BINDING b,unsigned target) noexcept {
 if(target>N||!VERIFY(s,expected,b))return false;
 STATE next{};if(!BEGIN(next,b,expected,s.origin))return false;
 for(unsigned i=0;i<target;++i)if(!STEP(next,expected,b))return false;
 s=next;return true;
}
// Lossless wire holds ESSENCE. Checkpoint metadata remains separate and
// must be matched to independently supplied expected run and clock.
struct CHECKPOINT {K::BINDING binding{};G::CLOCK origin{},clock{};unsigned seam{};
 M::SPARSE::WIRE wire{};};
constexpr bool SAVE(const STATE& s,const J::RECORD& expected,K::BINDING b,CHECKPOINT& out) noexcept {
 if(s.seam!=MID||!VERIFY(s,expected,b))return false;
 const auto p=M::SPARSE::ENCODE_I(expected);if(p.status!=J::STATUS::PASS)return false;
 out={b,s.origin,s.clock,s.seam,p.wire};return true;
}
constexpr K::STATUS RESTORE(STATE& out,const CHECKPOINT& c,const J::RECORD& expected,
 K::BINDING b,G::CLOCK origin,const J::EVIDENCE& e) noexcept {
 if(!K::SAME(c.binding,b)||c.seam!=MID||!SAME_CLOCK(c.origin,origin))return K::STATUS::REJECTED;
 const auto w=M::SPARSE::VERIFY(c.wire,expected,e);
 if(w==J::STATUS::REJECTED)return K::STATUS::REJECTED;
 STATE next{};if(!BEGIN(next,b,expected,origin)||!SEEK(next,expected,b,MID)||
 !SAME_CLOCK(next.clock,c.clock))return K::STATUS::REJECTED;
 if(w!=J::STATUS::PASS)return K::STATUS::HOLD;
 out=next;return K::STATUS::PASS;
}
// TIMERGON gate preserves deadline and explicit ACK distinctions.
constexpr K::STATUS REVIEW(const STATE& s,const J::RECORD& expected,const G::INPUT& t) noexcept {
 if(!VERIFY(s,expected,t.binding)||s.seam!=MID||
 !SAME_CLOCK(s.clock,t.time.clock)||G::BEFORE(s.origin,t.time.timeout)||
 G::BEFORE(t.time.timedue,s.clock))return K::STATUS::REJECTED;
 return G::INSPECT(t); // HOLD even with structural checkpoint PASS
}
}
