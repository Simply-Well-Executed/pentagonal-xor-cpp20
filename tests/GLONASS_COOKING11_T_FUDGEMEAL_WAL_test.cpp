/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_FUDGEMEAL_WAL.hpp"
namespace W=GLONASS::COOKING11::T::FUDGEMEAL::WAL;
namespace T=W::T;namespace R=W::R;namespace C=W::C;namespace D=W::D;namespace J=W::J;
bool FIXTURES() noexcept {
 constexpr C::CONTEXT c{{23,1,7,9},81,17};
 constexpr T::G::CLOCK origin{2,80,true};
 J::RECORD source{};source.custody={23,1,7};const T::ESSENCE e(source);
 R::JOURNAL<64> journal(e,c.binding,origin,17,1000);
 if(journal.BEGIN()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(journal.STEP()!=R::RESULT::ACCEPTED)return false;
 if(journal.SAVEPOINT()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<3;++i)if(journal.STEP()!=R::RESULT::ACCEPTED)return false;
 W::Q::V::ITEM manifest[62]{};C::ACK acks[62]{};J::U8 bytes[62*195]{};
 J::EVIDENCE all{};for(auto& x:all.lane)x=J::WITNESS::VERIFIED;
 auto fill=[&](unsigned i) noexcept {
  if(!journal.READ(i,manifest[i].expected))return false;
  const auto r=manifest[i].expected;const auto p=C::PACK(c,r);
  if(p.status!=J::STATUS::PASS)return false;
  manifest[i].wire=p.wire;manifest[i].evidence=all;
  for(unsigned k=0;k<195;++k)bytes[i*195+k]=p.wire.bytes[k];
  acks[i]={c,r.lsn,r.previous,i+1,{0,i},D::H::SAVE_STATUS::NATIVE_ACKNOWLEDGED,
   J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,p.wire};return true;
 };
 for(unsigned i=0;i<61;++i)if(!fill(i))return false;
 constexpr D::REQUEST req{c,41,1061,1058};
 const auto pack=D::PACK(req);if(pack.status!=J::STATUS::PASS)return false;
 D::RECEIPT intent{req,71,{0,70},D::H::SAVE_STATUS::NATIVE_ACKNOWLEDGED,
 J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,pack.wire};
 W::Q::OUTPUT out{};
 if(W::Q::COORDINATE(out,bytes,61*195,manifest,61,acks,61,c,e,origin,1000,req,intent,all).status
 !=W::Q::STATUS::PROPOSED)return false;
 W::REQUEST write{c,1062,out.midpoint};
 auto run=[&](unsigned length,unsigned count,unsigned ack_count) noexcept {
  return W::ADMIT(write,bytes,length,manifest,count,acks,ack_count,c,e,origin,1000,req,intent,all);
 };
 auto r=run(61*195,61,61);
 if(r.status!=W::STATUS::HOLD||r.claimed!=1061||r.native_write_permitted)return false;
 if(journal.REPLAY(out.proposal)!=R::RESULT::ACCEPTED||!fill(61))return false;
 for(unsigned n=1;n<195;++n){
  r=run(61*195+n,62,61);
  if(r.status!=W::STATUS::HOLD||r.native_write_permitted)return false;
 }
 r=run(62*195,62,61);
 if(r.status!=W::STATUS::HOLD||r.claimed!=1061)return false;
 r=run(62*195,62,62);
 if(r.status!=W::STATUS::MODEL_READY||r.claimed!=1062||r.native_write_permitted)return false;
 acks[61].flush=J::WITNESS::MISSING;
 if(run(62*195,62,62).status!=W::STATUS::HOLD)return false;
 acks[61].flush=J::WITNESS::VERIFIED;
 for(unsigned i=0;i<T::FUDGEMEAL::SIZE;++i){
  write.midpoint.bytes[i]^=1;
  if(run(62*195,62,62).status!=W::STATUS::REJECTED)return false;
  write.midpoint.bytes[i]^=1;
 }
 write.required_lsn=1061;if(run(62*195,62,62).status!=W::STATUS::REJECTED)return false;
 write.required_lsn=1062;write.context.binding.run++;
 if(run(62*195,62,62).status!=W::STATUS::REJECTED)return false;
 return W::NATIVE_PERSISTENCE==D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
int main(){return FIXTURES()?0:1;}
