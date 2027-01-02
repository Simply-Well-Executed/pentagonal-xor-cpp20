/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_REEL_RECOVERY.hpp"
namespace T=GLONASS::COOKING11::T;
namespace R=T::REEL_TIME;
namespace C=R::CUSTODY;
namespace V=R::RECOVERY;
bool FIXTURES() noexcept {
 constexpr T::K::BINDING b{23,1,7,9};
 constexpr C::CONTEXT c{b,81,17};
 constexpr T::G::CLOCK origin{2,80,true};
 T::J::RECORD source{};source.custody={23,1,7};
 const T::ESSENCE e(source);
 R::JOURNAL<128> j(e,b,origin,17,1000);
 if(j.BEGIN()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(j.STEP()!=R::RESULT::ACCEPTED)return false;
 if(j.SAVEPOINT()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<3;++i)if(j.STEP()!=R::RESULT::ACCEPTED)return false;
 V::ITEM items[128]{};
 auto fill=[&](unsigned i) noexcept {
  if(!j.READ(i,items[i].expected))return false;
  auto p=C::PACK(c,items[i].expected);
  if(p.status!=T::J::STATUS::PASS)return false;
  items[i].wire=p.wire;
  for(auto& w:items[i].evidence.lane)w=T::J::WITNESS::VERIFIED;
  return true;
 };
 for(unsigned i=0;i<j.SIZE();++i)if(!fill(i))return false;
 auto a=V::ANALYZE(items,61,c,e,origin,1000);
 if(a.status!=V::STATUS::READY||a.last!=1061||a.savepoint!=1058||a.seam!=59)return false;
 T::STATE out{};
 if(V::REDO(out,items,61,c,e,origin,1000)!=V::STATUS::COMPLETE||out.seam!=59)return false;
 R::RECORD proposed{};
 const V::INTENT intent{c,1061,1058,T::J::WITNESS::VERIFIED};
 if(V::RESUME(proposed,items,61,c,e,origin,1000,intent)!=V::STATUS::READY||
 proposed.lsn!=1062||proposed.before!=59||proposed.after!=56||
 proposed.op!=R::OP::COMPENSATE||proposed.target!=1058)return false;
 // Interruption before append: same proposal on retry.
 R::RECORD retry{};
 if(V::RESUME(retry,items,61,c,e,origin,1000,intent)!=V::STATUS::READY||!R::SAME(proposed,retry))return false;
 if(j.REPLAY(proposed)!=R::RESULT::ACCEPTED||!fill(61))return false;
 // Interruption after retained append: no duplicate compensation.
 if(V::RESUME(retry,items,62,c,e,origin,1000,intent)!=V::STATUS::COMPLETE)return false;
 if(V::REDO(out,items,62,c,e,origin,1000)!=V::STATUS::COMPLETE||out.seam!=56||
 out.clock.tick!=3||out.clock.tock!=36)return false;
 if(V::UNDO(proposed,items,62,c,e,origin,1000)!=V::STATUS::READY||
 proposed.op!=R::OP::ABORT||proposed.lsn!=1063||proposed.after!=0)return false;
 if(j.REPLAY(proposed)!=R::RESULT::ACCEPTED||!fill(62))return false;
 if(V::UNDO(retry,items,63,c,e,origin,1000)!=V::STATUS::COMPLETE||
 V::REDO(out,items,63,c,e,origin,1000)!=V::STATUS::COMPLETE||out.seam!=0)return false;
 // Missing evidence never publishes a state; later contradiction wins.
 items[0].evidence.lane[0]=T::J::WITNESS::MISSING;
 if(V::REDO(out,items,61,c,e,origin,1000)!=V::STATUS::HOLD||out.seam!=0)return false;
 items[60].wire.bytes[82]^=1;
 if(V::ANALYZE(items,61,c,e,origin,1000).status!=V::STATUS::REJECTED)return false;
 items[60].wire.bytes[82]^=1;
 items[0].evidence.lane[0]=T::J::WITNESS::VERIFIED;
 auto wrong=intent;wrong.context.binding.run++;
 if(V::RESUME(retry,items,61,c,e,origin,1000,wrong)!=V::STATUS::REJECTED)return false;
 return V::ANALYZE(items,0,c,e,origin,1000).status==V::STATUS::HOLD;
}
int main(){return FIXTURES()?0:1;}
