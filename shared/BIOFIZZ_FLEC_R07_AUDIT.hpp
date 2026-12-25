/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R07_NATIVE.hpp"
// P5 evidence ledger. Structural completeness does not establish authenticity or acceptance.
namespace GLONASS::BIOFIZZ::FLEC_R07::AUDIT {
namespace N=NATIVE;using N::U;using N::DIGEST;
inline constexpr unsigned MODULES=5,GATES=9,ALL=(1u<<GATES)-1;
inline constexpr bool RELEASE_HOLD=true,LOT42_AUTHORIZED=false;
enum class GATE:unsigned {CUSTODY,ORACLE,NATIVE_BUILD,NATIVE_TEST,DEPENDENCIES,SCHEDULING,MEMORY,PENCE,INDEPENDENT_REVIEW};
enum class FINDING:unsigned {MISSING,RECORDED_MATCH,RECORDED_CONTRADICTION};
struct EXPECTED {U module{},revision{};DIGEST manifest{};};
struct EVIDENCE {U module{},revision{},reviewer{},receipt_id{};GATE gate{};FINDING finding{};DIGEST manifest{},artifact{};};
struct INPUT {unsigned count{};EVIDENCE record[MODULES*GATES]{};};
struct WITNESS {U module{},revision{};unsigned missing{},contradicted{},recorded{};};
struct LEDGER {WITNESS module[MODULES]{};unsigned structurally_complete{},accepted{};bool release_hold{true};};
constexpr bool reconcile(const EXPECTED (&expected)[MODULES],const INPUT& in,LEDGER& out) noexcept {
 if(in.count>MODULES*GATES)return false;
 LEDGER t{};
 for(unsigned i=0;i<MODULES;++i){
  const auto& x=expected[i];
  if(!x.module||!x.revision||!N::present(x.manifest)||(i&&x.module<=expected[i-1].module))return false;
  t.module[i]={x.module,x.revision,ALL,0,0};
 }
 for(unsigned j=0;j<in.count;++j){
  const auto& e=in.record[j];
  if(unsigned(e.gate)>=GATES||unsigned(e.finding)>2||!e.receipt_id||!e.reviewer||
  !N::present(e.manifest)||!N::present(e.artifact))return false;
  unsigned index=MODULES;
  for(unsigned i=0;i<MODULES;++i)if(e.module==expected[i].module)index=i;
  if(index==MODULES)return false;
  for(unsigned k=0;k<j;++k)if(in.record[k].receipt_id==e.receipt_id||
   (in.record[k].module==e.module&&in.record[k].gate==e.gate))return false;
  auto& w=t.module[index];const auto& x=expected[index];const unsigned bit=1u<<unsigned(e.gate);
  if(e.revision!=x.revision||!N::same(e.manifest,x.manifest)||e.finding==FINDING::RECORDED_CONTRADICTION){
   w.contradicted|=bit;w.missing&=~bit;
  }else if(e.finding==FINDING::RECORDED_MATCH){w.recorded|=bit;w.missing&=~bit;}
 }
 for(unsigned i=0;i<MODULES;++i)if(!t.module[i].missing&&!t.module[i].contradicted&&t.module[i].recorded==ALL)++t.structurally_complete;
 // Release acceptance and independent authority are deliberately outside this data model.
 out=t;return true;
}
constexpr bool fixture() noexcept {
 EXPECTED x[MODULES]{};DIGEST h{};h.byte[0]=1;
 for(unsigned i=0;i<MODULES;++i)x[i]={i+1,1,h};
 INPUT in{};LEDGER l{};
 if(!reconcile(x,in,l)||l.module[0].missing!=ALL||l.accepted||!l.release_hold)return false;
 for(unsigned i=0;i<GATES;++i)in.record[i]={1,1,2,i+1,static_cast<GATE>(i),FINDING::RECORDED_MATCH,h,h};
 in.count=GATES;
 if(!reconcile(x,in,l)||l.structurally_complete!=1||l.accepted||!l.release_hold)return false;
 in.record[0].revision=2;
 if(!reconcile(x,in,l)||l.structurally_complete||l.module[0].contradicted!=1)return false;
 in.record[1].receipt_id=1;
 return !reconcile(x,in,l)&&l.module[0].contradicted==1&&l.release_hold;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R07::AUDIT
