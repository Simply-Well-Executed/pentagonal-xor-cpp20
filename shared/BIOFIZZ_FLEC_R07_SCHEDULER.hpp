/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R07_MEMORY.hpp"
// P3 deterministic dispatch plan only. No threads, native concurrency or execution receipt.
namespace GLONASS::BIOFIZZ::FLEC_R07::SCHEDULER {
namespace M=MEMORY;using M::U;
inline constexpr unsigned CAP=M::CAP;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class MODE:unsigned {GOLDEN,VAMPIRE};
struct INPUT {U base_bytes{};unsigned count{},worker_limit{};M::REQUEST job[CAP]{};};
struct DISPATCH {M::TOKEN token{};unsigned wave{},worker{};U pages{};};
struct PLAN {MODE mode{};unsigned count{},waves{};U peak_pages{};DISPATCH dispatch[CAP]{};};
constexpr bool empty(const M::REQUEST& r) noexcept {
 return !r.token.job&&!r.token.generation&&!r.workspace&&!r.stack&&!r.output&&!r.overhead;
}
constexpr bool schedule(MODE mode,const INPUT& in,PLAN& out) noexcept {
 if(unsigned(mode)>1||!in.count||in.count>CAP||!in.worker_limit||in.worker_limit>CAP)return false;
 M::STATE state{};if(!M::initialize(in.base_bytes,state))return false;
 PLAN t{};t.mode=mode;t.count=in.count;t.peak_pages=state.base_pages;
 const unsigned limit=mode==MODE::VAMPIRE?1:in.worker_limit;
 unsigned wave=0,workers=0;
 for(unsigned i=0;i<CAP;++i){
  const auto& r=in.job[i];
  if(i>=in.count){if(!empty(r))return false;continue;}
  if(i&&(r.token.job<=in.job[i-1].token.job||r.token.generation<=in.job[i-1].token.generation))return false;
  U need=0,used=0,total=0;
  if(!M::charge(r,need)||!M::used(state,used))return false;
  if(workers==limit||!M::add_pages(used,need,total)){
   // Planning barrier: symbolic reclamation only. Actual launch of next wave requires
   // authenticated terminal/join/reclamation evidence; plan itself grants no launch authority.
   for(unsigned j=0;j<CAP;++j)if(state.slot[j].pages){
    const auto token=state.slot[j].token;
    if(!M::release(state,{token,true,true,true}))return false;
   }
   ++wave;workers=0;
  }
  if(!M::admit(state,r)||!M::used(state,total))return false;
  if(total>t.peak_pages)t.peak_pages=total;
  t.dispatch[i]={r.token,wave,workers,need};++workers;
 }
 t.waves=wave+1;out=t;return true;
}
struct VALUE {M::TOKEN token{};U witness{};bool present{};};
struct LEDGER {unsigned count{};VALUE value[CAP]{};};
enum class STATUS:unsigned {HAZARD,CONTRADICTED,MATCH};
// Completion order is not canonical order. Match by token; preserve missing vs contradiction.
struct COMPARISON {unsigned missing{},contradicted{};STATUS status{};};
constexpr bool reconcile(const PLAN& plan,const LEDGER& golden,const LEDGER& vampire,COMPARISON& out) noexcept {
 if(!plan.count||plan.count>CAP||golden.count>plan.count||vampire.count>plan.count)return false;
 unsigned missing=0,bad=0;
 for(unsigned i=0;i<plan.count;++i){
  const auto token=plan.dispatch[i].token;
  if(!token.job||!token.generation||(i&&token.job<=plan.dispatch[i-1].token.job))return false;
  for(unsigned j=0;j<i;++j)if(token.generation==plan.dispatch[j].token.generation)return false;
  const VALUE* g=nullptr;const VALUE* v=nullptr;
  for(unsigned j=0;j<golden.count;++j)if(M::same(golden.value[j].token,token)){if(g)return false;g=&golden.value[j];}
  for(unsigned j=0;j<vampire.count;++j)if(M::same(vampire.value[j].token,token)){if(v)return false;v=&vampire.value[j];}
  if(!g||!v||!g->present||!v->present)missing|=1u<<i;
  else if(g->witness!=v->witness)bad|=1u<<i;
 }
 for(unsigned i=0;i<golden.count;++i){bool found=false;for(unsigned j=0;j<plan.count;++j)if(M::same(golden.value[i].token,plan.dispatch[j].token))found=true;if(!found)return false;}
 for(unsigned i=0;i<vampire.count;++i){bool found=false;for(unsigned j=0;j<plan.count;++j)if(M::same(vampire.value[i].token,plan.dispatch[j].token))found=true;if(!found)return false;}
 out={missing,bad,bad?STATUS::CONTRADICTED:missing?STATUS::HAZARD:STATUS::MATCH};return true;
}
constexpr bool fixture() noexcept {
 INPUT x{};x.base_bytes=M::PAGE;x.count=3;x.worker_limit=2;
 for(unsigned i=0;i<3;++i)x.job[i]={{i+1,i+1},M::PAGE,M::PAGE,M::PAGE,M::PAGE};
 PLAN g{},v{};
 if(!schedule(MODE::GOLDEN,x,g)||!schedule(MODE::VAMPIRE,x,v)||g.waves!=2||v.waves!=3||
 g.peak_pages!=9||v.peak_pages!=5||g.dispatch[2].wave!=1||g.dispatch[2].worker!=0)return false;
 LEDGER a{},b{};a.count=b.count=3;
 for(unsigned i=0;i<3;++i){a.value[i]={g.dispatch[2-i].token,3-i,true};b.value[i]={v.dispatch[i].token,i+1,true};}
 COMPARISON c{};
 if(!reconcile(g,a,b,c)||c.status!=STATUS::MATCH)return false;
 a.value[0].present=false;b.value[0].witness=99;
 return reconcile(g,a,b,c)&&c.missing==4&&c.contradicted==1&&c.status==STATUS::CONTRADICTED;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R07::SCHEDULER
