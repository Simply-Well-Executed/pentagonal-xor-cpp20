/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_RECOVERY_COORDINATOR.hpp"
namespace Q=GLONASS::COOKING11::T::REEL_TIME::RECOVERY::COORDINATOR;
namespace T=Q::T;namespace R=Q::R;namespace C=Q::C;namespace D=Q::D;namespace J=Q::J;
bool FIXTURES() noexcept {
 constexpr C::CONTEXT c{{23,1,7,9},81,17};
 constexpr T::G::CLOCK origin{2,80,true};
 J::RECORD source{};source.custody={23,1,7};const T::ESSENCE e(source);
 R::JOURNAL<64> journal(e,c.binding,origin,17,1000);
 if(journal.BEGIN()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<56;++i)if(journal.STEP()!=R::RESULT::ACCEPTED)return false;
 if(journal.SAVEPOINT()!=R::RESULT::ACCEPTED)return false;
 for(unsigned i=0;i<3;++i)if(journal.STEP()!=R::RESULT::ACCEPTED)return false;
 Q::V::ITEM manifest[62]{};C::ACK acks[62]{};
 J::U8 bytes[62*195]{};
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
 Q::OUTPUT out{};
 auto run=[&](unsigned length,unsigned count,unsigned ack_count) noexcept {
  return Q::COORDINATE(out,bytes,length,manifest,count,acks,ack_count,c,e,origin,1000,req,intent,all);
 };
 auto report=run(61*195,61,61);
 if(report.status!=Q::STATUS::PROPOSED||report.claimed!=1061||
 !out.has_proposal||out.state.seam!=59||out.proposal.lsn!=1062)return false;
 const auto proposal=out.proposal;
 T::STATE midpoint{};
 if(T::FUDGEMEAL::REVEAL(midpoint,out.midpoint,e,c.binding,origin,all)!=T::K::STATUS::PASS||
 midpoint.seam!=56)return false;
 if(run(61*195,61,60).status!=Q::STATUS::HOLD||!R::SAME(out.proposal,proposal))return false;
 acks[10].flush=J::WITNESS::MISSING;acks[11].receipt=acks[10].receipt;
 if(run(61*195,61,61).status!=Q::STATUS::REJECTED||!R::SAME(out.proposal,proposal))return false;
 acks[10].flush=J::WITNESS::VERIFIED;acks[11].receipt=12;
 if(journal.REPLAY(proposal)!=R::RESULT::ACCEPTED||!fill(61))return false;
 for(unsigned n=1;n<195;++n)
  if(run(61*195+n,62,61).status!=Q::STATUS::HOLD||!out.has_proposal)return false;
 if(run(62*195,62,61).status!=Q::STATUS::HOLD)return false;
 bytes[62*195-1]^=1;
 if(run(62*195,62,62).status!=Q::STATUS::REJECTED)return false;
 bytes[62*195-1]^=1;
 report=run(62*195,62,62);
 if(report.status!=Q::STATUS::RECONCILED||report.claimed!=1062||out.has_proposal||out.state.seam!=56)return false;
 return Q::NATIVE_PERSISTENCE==D::H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
}
int main(){return FIXTURES()?0:1;}
