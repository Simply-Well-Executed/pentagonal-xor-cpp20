/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_ROLLBACK_INTENT.hpp"
namespace D=GLONASS::COOKING11::T::REEL_TIME::RECOVERY::DURABLE_INTENT;
namespace T=D::T;namespace V=D::V;namespace R=D::R;namespace J=D::J;
bool FIXTURES() noexcept {
 constexpr D::C::CONTEXT c{{23,1,7,9},81,17};
 constexpr T::G::CLOCK origin{2,80,true};
 J::RECORD source{};source.custody={23,1,7};const T::ESSENCE e(source);
 R::JOURNAL<128> j(e,c.binding,origin,17,1000);
 if(j.BEGIN()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(j.STEP()!=R::RESULT::ACCEPTED)return false;
 if(j.SAVEPOINT()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<3;++i)if(j.STEP()!=R::RESULT::ACCEPTED)return false;
 V::ITEM items[128]{};
 J::EVIDENCE all{};for(auto& w:all.lane)w=J::WITNESS::VERIFIED;
 auto fill=[&](unsigned i) noexcept {
  if(!j.READ(i,items[i].expected))return false;
  const auto p=D::C::PACK(c,items[i].expected);
  if(p.status!=J::STATUS::PASS)return false;
  items[i].wire=p.wire;items[i].evidence=all;return true;
 };
 for(unsigned i=0;i<j.SIZE();++i)if(!fill(i))return false;
 constexpr D::REQUEST req{c,41,1061,1058};
 const auto p=D::PACK(req);if(p.status!=J::STATUS::PASS||p.wire.length!=195)return false;
 D::REQUEST decoded{};const auto raw=D::M::SPARSE::RECOVER(p.wire);
 if(raw.status!=J::STATUS::PASS||!D::DECODE(raw.value,decoded)||decoded.identity!=41||
 decoded.tail!=1061||decoded.target!=1058)return false;
 D::RECEIPT ack{req,71,{0,1},D::H::SAVE_STATUS::NATIVE_ACKNOWLEDGED,
 J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,p.wire};
 R::RECORD out{};
 auto resume=[&](unsigned count,const D::RECEIPT& a,D::U watermark,J::WITNESS w) noexcept {
  return D::RESUME(out,items,count,c,e,origin,1000,req,a,all,watermark,w);
 };
 auto bad=ack;bad.flush=J::WITNESS::MISSING;
 if(resume(61,bad,1061,J::WITNESS::VERIFIED)!=D::STATUS::HOLD||out.lsn)return false;
 bad.readback=J::WITNESS::CONTRADICTED;
 if(resume(61,bad,1061,J::WITNESS::VERIFIED)!=D::STATUS::REJECTED||out.lsn)return false;
 if(resume(61,ack,1060,J::WITNESS::VERIFIED)!=D::STATUS::HOLD||
 resume(61,ack,1062,J::WITNESS::VERIFIED)!=D::STATUS::REJECTED||
 resume(61,ack,1061,J::WITNESS::MISSING)!=D::STATUS::HOLD)return false;
 if(resume(61,ack,1061,J::WITNESS::VERIFIED)!=D::STATUS::PROPOSED||
 out.lsn!=1062||out.target!=1058||out.before!=59||out.after!=56)return false;
 const auto proposal=out;
 if(resume(61,ack,1061,J::WITNESS::VERIFIED)!=D::STATUS::PROPOSED||!R::SAME(out,proposal))return false;
 if(j.REPLAY(proposal)!=R::RESULT::ACCEPTED||!fill(61))return false;
 if(resume(62,ack,1061,J::WITNESS::VERIFIED)!=D::STATUS::HOLD||
 resume(62,ack,1062,J::WITNESS::VERIFIED)!=D::STATUS::RECONCILED||!R::SAME(out,proposal))return false;
 for(unsigned i=0;i<195;++i){
  bad=ack;bad.bytes.bytes[i]^=1;
  if(D::ADMIT(bad,req,all)!=J::STATUS::REJECTED)return false;
 }
 bad=ack;bad.request.context.binding.run++;
 if(D::ADMIT(bad,req,all)!=J::STATUS::REJECTED)return false;
 return D::NATIVE_PERSISTENCE==D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
int main(){return FIXTURES()?0:1;}
