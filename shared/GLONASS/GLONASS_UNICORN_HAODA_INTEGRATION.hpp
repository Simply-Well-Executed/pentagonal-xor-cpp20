// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NERD_BENCH.hpp"
namespace GLONASS::UNICORN::HAODA_INTEGRATION {
namespace H=HAODA;namespace F=H::FIVE_LANES;namespace T=H::TORNRADAM;
using U=H::U;
struct BUNDLE {
 T::KEY key{};H::ID base{},next{};U record{},source{};
 F::WIRE lane[5]{};U parity[103]{};U bytes{};
};
// Local qualification envelope. Parity sidecar is charged as 824 bytes;
// key and record/source custody fields are charged as 48 bytes.
// This is not a serialized external envelope or authentication protocol.
inline constexpr U SIDECAR=103*8+6*8;
template<unsigned N> constexpr bool stage(const T::RECORD (&r)[N],unsigned count,
 U winner,H::ID baseline_id,const H::PAGE& baseline,BUNDLE& out) noexcept {
 T::LEDGER<N> l{};if(T::rank(r,count,l)!=T::RESULT::READY)return false;
 for(unsigned i=0;i<count;++i){
  const auto& a=r[i];
  if(a.record!=winner||l.entry[i].state!=T::STATE::RADAM)continue;
  if(!H::same(a.base,baseline_id))return false;
  BUNDLE b{};b.key=a.key;b.base=a.base;b.next=a.next;b.record=a.record;b.source=a.source;b.bytes=SIDECAR;
  H::DIFF d{};if(!H::compare(a.base,a.next,baseline,a.payload,d))return false;
  for(unsigned j=0;j<103;++j)b.parity[j]=d.parity[j];
  for(unsigned j=0;j<5;++j){
   F::FRAGMENT f{};if(!F::encode(baseline,a.payload,a.base,a.next,j,f)||!F::serialize(f,b.lane[j]))return false;
   b.bytes+=b.lane[j].size;
  }
  out=b;return true;
 }
 return false;
}
// Independent expected record and baseline content are caller-owned.
// Validate all lanes and parity before atomically charging logical credit
// and publishing a page. No mutation on rejected input.
constexpr bool receive(const BUNDLE& b,const T::RECORD& expected,H::ID actual,
 const H::PAGE& baseline,const H::PAGE& trusted_baseline,U overhead,
 OC7::CREDIT& credit,H::PAGE& out) noexcept {
 if(!T::valid_record(expected)||!expected.admitted||!T::same_key(b.key,expected.key)||
 b.record!=expected.record||b.source!=expected.source||!H::same(b.base,expected.base)||
 !H::same(b.next,expected.next)||!H::same(actual,b.base)||!H::equal(baseline,trusted_baseline))return false;
 F::COREAO c(b.base,b.next);U bytes=SIDECAR;
 for(unsigned i=0;i<5;++i){if(!c.accept(b.lane[i]))return false;bytes+=b.lane[i].size;}
 if(bytes!=b.bytes)return false;
 H::PAGE p{};if(!c.reconcile(actual,baseline,expected.payload,p))return false;
 H::DIFF d{};if(!H::compare(b.base,b.next,baseline,p,d))return false;
 for(unsigned i=0;i<103;++i)if(b.parity[i]!=d.parity[i])return false;
 if(!credit.spend(bytes,overhead))return false;
 out=p;return true;
}
// Complete a local render ticket, then stage its exact page through the
// ranked envelope. The original raster reference is checked by JUGGLER.
// This fixture retains independent baseline and expected target copies.
inline bool regression() noexcept {
 JUGGLER::FLIGHT<2> flight(1);
 SHADERS::JOB j{{{0,0,10,10,2,1,2},{1,2,3,255},{},2},-32,-32};
 QUARTERBACK::WORK w{};QUARTERBACK::COMPLETION done{};
 ENDLESS_COREAO::TICKET ticket{};H::PAGE target{},base{},out{};
 if(!flight.submit(1,7,j,w)||!QUARTERBACK::execute(w,done)||
 !flight.complete(done)||!flight.drain(ticket,target)||!H::equal(target,done.page))return false;
 T::RECORD r[2]{};
 for(unsigned i=0;i<2;++i){r[i].key={1,1,0,7};r[i].base={7,1};r[i].next=ticket.id;
  r[i].record=i+1;r[i].source=ticket.source;r[i].payload=target;r[i].admitted=true;}
 BUNDLE b{};if(stage(r,2,2,{7,1},base,b)||!stage(r,2,1,{7,1},base,b))return false;
 OC7::CREDIT credit;
 if(receive(b,r[0],{7,1},base,base,0,credit,out)||!credit.advance(1))return false;
 U before=credit.available();auto bad=b;bad.parity[0]^=1;
 if(receive(bad,r[0],{7,1},base,base,0,credit,out)||credit.available()!=before||!H::equal(out,base))return false;
 auto wrong=base;wrong.word[0]=1;
 if(receive(b,r[0],{7,1},wrong,base,0,credit,out)||credit.available()!=before)return false;
 bad=b;bad.lane[0]=bad.lane[1];
 if(receive(bad,r[0],{7,1},base,base,0,credit,out)||credit.available()!=before)return false;
 auto tmp=b.lane[0];b.lane[0]=b.lane[4];b.lane[4]=tmp;
 return receive(b,r[0],{7,1},base,base,36,credit,out)&&H::equal(out,target)&&
 credit.available()==before-b.bytes-36;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_TRANSPORT=false,RELEASE_HOLD=true;
}
