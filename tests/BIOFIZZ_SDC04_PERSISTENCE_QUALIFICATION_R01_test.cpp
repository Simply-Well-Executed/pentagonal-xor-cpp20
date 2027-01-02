/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
    (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_SDC04_PERSISTENCE_QUALIFICATION_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::SDC04_PERSISTENCE_QUALIFICATION_R01;
static Evidence evidence{};
void add(R::Trace& t,const R::Plan& p,R::Stage s,U off,U before,U after,U bytes,bool read) noexcept {
 const U i=t.used++;
 t.item[i]={s,R::Outcome::success,p.file,p.generation,p.lease,
 static_cast<I>(off),static_cast<I>(before),static_cast<I>(after),bytes,bytes,0ULL,
 read?R::PAGE:0ULL,bytes!=0ULL,false,read};
 if(read){
  auto& w=evidence.reads[evidence.read_used++];
  w.event_index=i;w.offset=off;
  const U j=off/R::PAGE-static_cast<U>(p.first);
  for(U b=0ULL;b<R::PAGE;++b)w.bytes.byte[b]=evidence.expected[j].byte[b];
 }
}
// Authored separately from R01 expected() and overlay qualify(); not independent PENCE.
void fixture(const R::Plan& p,R::Trace& t) noexcept {
 t.used=0ULL;evidence.plan=p;evidence.read_used=0ULL;
 const U n=static_cast<U>(p.data_pages),base=static_cast<U>(p.first)*R::PAGE;
 evidence.expected_used=n+1ULL;
 for(U j=0ULL;j<=n;++j)for(U b=0ULL;b<R::PAGE;++b)
  evidence.expected[j].byte[b]=static_cast<B>((29ULL*b+73ULL+j+b/256ULL)%256ULL);
 U end=base;
 add(t,p,R::Stage::validate,end,end,end,0ULL,false);
 add(t,p,R::Stage::reserve,end,end,end,0ULL,false);
 for(U j=0ULL;j<n;++j){
  const U old=end;end+=R::PAGE;
  add(t,p,R::Stage::data_write,old,old,end,R::PAGE,false);
  add(t,p,R::Stage::data_read,old,end,end,R::PAGE,true);
 }
 add(t,p,R::Stage::barrier_a,end,end,end,0ULL,false);
 const U old=end;end+=R::PAGE;
 add(t,p,R::Stage::seal_write,old,old,end,R::PAGE,false);
 add(t,p,R::Stage::seal_read,old,end,end,R::PAGE,true);
 add(t,p,R::Stage::barrier_b,end,end,end,0ULL,false);
 for(U j=0ULL;j<=n;++j)add(t,p,R::Stage::final_read,base+j*R::PAGE,end,end,R::PAGE,true);
}
bool good(const Report& r,U n) noexcept {
 return r.status==Status::candidate_only&&r.trace.status==R::Status::candidate_only&&
 r.write_bytes==(n+1ULL)*4096ULL&&r.read_bytes==2ULL*(n+1ULL)*4096ULL&&
 r.retain_evidence&&r.retain_lease_for_review;
}
int run() noexcept {
 R::Trace t{};
 for(U n=1ULL;n<=R::MAX_DATA;++n){
  for(U mode=0ULL;mode<2ULL;++mode){
   const I first=mode==0ULL?13LL:static_cast<I>(R::MAX_PAGES-n-1ULL);
   const R::Plan p{11ULL,22ULL,33ULL,first,static_cast<I>(n)};
   fixture(p,t);
   if(!good(qualify(p,t,evidence),n)||t.used!=3ULL*n+7ULL)return 1;
  }
 }
 const R::Plan p{11ULL,22ULL,33ULL,13LL,1LL};fixture(p,t);
 if(t.used!=10ULL||evidence.read_used!=4ULL)return 2;
 // Exhaust all short counts at each of six data-bearing events, plus overreport.
 for(U i=0ULL;i<t.used;++i){
  if(t.item[i].requested==0ULL)continue;
  for(U count=0ULL;count<=4097ULL;++count){
   if(count==4096ULL)continue;
   R::Trace x=t;x.item[i].count=count;
   const auto r=qualify(p,x,evidence);
   if(r.status!=Status::trace_hold||r.trace.status!=R::Status::short_uncertain||
      r.trace.first_issue!=i||!r.retain_lease_for_review)return 3;
  }
 }
 // Every strict prefix and unknown completion; neither can authorize another attempt.
 for(U i=0ULL;i<t.used;++i){
  R::Trace x=t;x.used=i;
  if(qualify(p,x,evidence).status!=Status::trace_hold)return 4;
  x=t;x.item[i].outcome=R::Outcome::unknown;
  if(qualify(p,x,evidence).status!=Status::trace_hold)return 5;
 }
 // Contradictory not-dispatched record, without a later write-shaped event.
 R::Trace x=t;x.used=3ULL;x.item[2].outcome=R::Outcome::not_dispatched;
 const auto c=qualify(p,x,evidence);
 if(c.status!=Status::contradictory_observation||c.issue!=2ULL||
    !c.retain_lease_for_review)return 6;
 // Witness corruption with forged equal difference sentinel in the original trace.
 for(U b=0ULL;b<R::PAGE;++b){
  auto& v=evidence.reads[0].bytes.byte[b];const B old=v;v=static_cast<B>(static_cast<U>(v)^1ULL);
  const auto r=qualify(p,t,evidence);v=old;
  if(r.status!=Status::evidence_mismatch||r.issue!=3ULL||r.difference!=b)return 7;
 }
 for(U k=0ULL;k<evidence.read_used;++k){
  auto& w=evidence.reads[k];const U i=w.event_index;
  w.event_index=i+1ULL;
  if(qualify(p,t,evidence).status!=Status::evidence_binding)return 8;
  w.event_index=i;
  const U off=w.offset;w.offset=off+1ULL;
  if(qualify(p,t,evidence).status!=Status::evidence_binding)return 9;
  w.offset=off;
  auto& v=w.bytes.byte[R::PAGE-1ULL];const B old=v;v=static_cast<B>(static_cast<U>(v)^1ULL);
  const auto r=qualify(p,t,evidence);v=old;
  if(r.status!=Status::evidence_mismatch||r.issue!=i||r.difference!=R::PAGE-1ULL)return 10;
 }
 evidence.read_used=MAX_READS+1ULL;
 if(qualify(p,t,evidence).status!=Status::evidence_count)return 11;
 evidence.read_used=4ULL;evidence.expected_used=0ULL;
 if(qualify(p,t,evidence).status!=Status::evidence_count)return 12;
 evidence.expected_used=2ULL;evidence.plan.lease^=1ULL;
 if(qualify(p,t,evidence).status!=Status::evidence_binding)return 13;
 evidence.plan=p;
 x=t;x.item[4].stage=R::Stage::barrier_b;
 if(qualify(p,x,evidence).status!=Status::trace_hold)return 14;
 x=t;x.item[7].outcome=R::Outcome::failed;
 if(qualify(p,x,evidence).status!=Status::trace_hold)return 15;
 x=t;x.used=R::MAX_EVENTS+1ULL;
 if(qualify(p,x,evidence).status!=Status::trace_hold)return 16;
 if(!good(qualify(p,t,evidence),1ULL))return 17;
 return 0;
}
}
static_assert(RELEASE_HOLD&&!NATIVE_QUALIFIED&&!RETRY_ENABLED&&!IO_ENABLED&&!ACK_ENABLED);
int main(){return run();}
