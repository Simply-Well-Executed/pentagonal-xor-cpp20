/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_REEL_CUSTODY.hpp"
namespace T=GLONASS::COOKING11::T;
namespace R=T::REEL_TIME;
namespace C=R::CUSTODY;
namespace J=T::J;
bool FIXTURES() noexcept {
 constexpr T::K::BINDING b{23,1,7,9};
 constexpr C::CONTEXT c{b,81,17};
 J::RECORD source{};source.custody={23,1,7};
 const T::ESSENCE e(source);
 R::JOURNAL<128> log(e,b,{2,80,true},17,1000);
 if(log.BEGIN()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(log.STEP()!=R::RESULT::ACCEPTED)return false;
 if(log.SAVEPOINT()!=R::RESULT::ACCEPTED||log.STEP()!=R::RESULT::ACCEPTED||
 log.ROLLBACK(1058)!=R::RESULT::ACCEPTED)return false;
 J::EVIDENCE all{};for(auto& w:all.lane)w=J::WITNESS::VERIFIED;
 C::WATERMARK mark(c,1000);
 R::JOURNAL<128> replay(e,b,{2,80,true},17,1000);
 for(unsigned i=0;i<log.SIZE();++i){
  R::RECORD r{},out{};if(!log.READ(i,r))return false;
  const auto p=C::PACK(c,r);
  if(p.status!=J::STATUS::PASS||p.wire.length!=195||
   C::VERIFY(p.wire,c,r,all,out)!=J::STATUS::PASS||!R::SAME(r,out))return false;
  if(replay.REPLAY(out)!=R::RESULT::ACCEPTED)return false;
  C::ACK a{c,r.lsn,r.previous,i+1,{0,i},C::H::SAVE_STATUS::NATIVE_ACKNOWLEDGED,
   J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,p.wire};
  auto bad=a;bad.flush=J::WITNESS::MISSING;
  if(mark.ADMIT(bad,r,all)!=J::STATUS::HOLD||mark.CLAIMED_LSN()!=r.lsn-1)return false;
  bad=a;bad.readback=J::WITNESS::CONTRADICTED;
  if(mark.ADMIT(bad,r,all)!=J::STATUS::REJECTED)return false;
  bad=a;bad.context.binding.run++;if(mark.ADMIT(bad,r,all)!=J::STATUS::REJECTED)return false;
  if(mark.ADMIT(a,r,all)!=J::STATUS::PASS||mark.CLAIMED_LSN()!=r.lsn||
   mark.ADMIT(a,r,all)!=J::STATUS::REJECTED)return false;
 }
 if(replay.STATE().seam!=56||mark.CLAIMED_LSN()!=1060||
 mark.NATIVE_PERSISTENCE()!=C::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED)return false;
 R::RECORD r{},out{};if(!log.READ(59,r))return false;
 const auto p=C::PACK(c,r);
 for(unsigned i=0;i<p.wire.length;++i){
  auto bad=p.wire;bad.bytes[i]^=1;
  if(C::VERIFY(bad,c,r,all,out)!=J::STATUS::REJECTED)return false;
 }
 return true;
}
int main(){return FIXTURES()?0:1;}
