/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS_COOKING11_OZZUS.hpp"
namespace O=GLONASS::COOKING11::OZZUS;
namespace J=O::J;namespace K=O::K;namespace G=O::G;
constexpr bool FIXTURES() noexcept {
 constexpr K::BINDING b{23,1,7,9};
 J::RECORD r{};r.custody={23,1,7};r.string.bytes[0]=49;r.string.length=1;
 r.integer.value=83;r.charset.scalar=0x1F409;
 O::STATE s{};constexpr G::CLOCK start{2,80,true};
 if(!O::BEGIN(s,b,r,start)||!O::SEEK(s,r,b,56))return false;
 if(s.seam!=56||s.clock.tick!=3||s.clock.tock!=36||!s.clock.forward)return false;
 // Independent coordinate oracle: odd indices opened, even indices pending.
 const auto e=J::ENCODE(r);
 for(unsigned i=0;i<113;++i)if(s.opened.data[i]!=(i%2?e.bytes.data[i]:0))return false;
 O::CHECKPOINT c{};if(!O::SAVE(s,r,b,c))return false;
 J::EVIDENCE all{};for(auto& w:all.lane)w=J::WITNESS::VERIFIED;
 O::STATE out{};
 if(O::RESTORE(out,c,r,b,start,all)!=K::STATUS::PASS||!O::VERIFY(out,r,b))return false;
 auto missing=all;missing.lane[0]=J::WITNESS::MISSING;
 if(O::RESTORE(out,c,r,b,start,missing)!=K::STATUS::HOLD||out.seam!=56)return false;
 auto bad=c;bad.clock.tock=37;
 if(O::RESTORE(out,bad,r,b,start,missing)!=K::STATUS::REJECTED||out.seam!=56)return false;
 bad=c;bad.wire.bytes[82]^=1;
 if(O::RESTORE(out,bad,r,b,start,all)!=K::STATUS::REJECTED)return false;
 if(O::RESTORE(out,c,r,{23,1,7,10},start,all)!=K::STATUS::REJECTED)return false;
 G::INPUT t{};t.binding=b;t.time.clock=s.clock;t.time.timein=start;
 t.time.timeout=start;t.time.timedue={4,0,true};
 if(O::REVIEW(s,r,t)!=K::STATUS::HOLD)return false;
 t.time.timedue={3,35,true};if(O::REVIEW(s,r,t)!=K::STATUS::REJECTED)return false;
 if(!O::SEEK(s,r,b,113)||!O::VERIFY(s,r,b)||O::STEP(s,r,b))return false;
 if(!O::SEEK(s,r,b,0)||!O::SAME_CLOCK(s.clock,start))return false;
 O::STATE edge{};if(!O::BEGIN(edge,b,r,{~K::U{0},99,true})||O::STEP(edge,r,b)||edge.seam!=0)return false;
 return true;
}
static_assert(FIXTURES());
int main(){return FIXTURES()?0:1;}
