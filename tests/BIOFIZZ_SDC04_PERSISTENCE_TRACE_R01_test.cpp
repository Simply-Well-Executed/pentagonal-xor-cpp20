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
#include "../shared/BIOFIZZ/BIOFIZZ_SDC04_PERSISTENCE_TRACE_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::SDC04_PERSISTENCE_TRACE_R01;
constexpr void add(Trace& t,const Plan& p,Stage s,U offset,U before,U after,U bytes,bool read) noexcept {
 t.item[t.used++]={s,Outcome::success,p.file,p.generation,p.lease,
  static_cast<I>(offset),static_cast<I>(before),static_cast<I>(after),
  bytes,bytes,0ULL,read?PAGE:0ULL,bytes!=0ULL,false,read};
}
// Independent fixture construction, no expected() call.
constexpr Trace good(const Plan& p) noexcept {
 Trace t{};const U base=static_cast<U>(p.first)*PAGE,n=static_cast<U>(p.data_pages);
 U end=base;
 add(t,p,Stage::validate,base,base,base,0ULL,false);
 add(t,p,Stage::reserve,base,base,base,0ULL,false);
 for(U j=0ULL;j<n;++j){
  const U old=end;end+=PAGE;
  add(t,p,Stage::data_write,old,old,end,PAGE,false);
  add(t,p,Stage::data_read,old,end,end,PAGE,true);
 }
 add(t,p,Stage::barrier_a,end,end,end,0ULL,false);
 const U seal=end;end+=PAGE;
 add(t,p,Stage::seal_write,seal,seal,end,PAGE,false);
 add(t,p,Stage::seal_read,seal,end,end,PAGE,true);
 add(t,p,Stage::barrier_b,end,end,end,0ULL,false);
 for(U j=0ULL;j<=n;++j)add(t,p,Stage::final_read,base+j*PAGE,end,end,PAGE,true);
 return t;
}
constexpr bool controls() noexcept {
 const Plan p{11ULL,22ULL,33ULL,13LL,2LL};const auto t=good(p);
 if(t.used!=13ULL||review(p,t).status!=Status::candidate_only)return false;
 Trace x=t;x.used=0ULL;
 if(review(p,x).status!=Status::short_missing)return false;
 x=t;x.used=1ULL;x.item[0].outcome=Outcome::failed;
 if(review(p,x).status!=Status::short_trust)return false;
 x=t;x.used=2ULL;x.item[1].outcome=Outcome::failed;
 if(review(p,x).status!=Status::short_resource)return false;
 x=t;x.used=3ULL;x.item[2].outcome=Outcome::unknown;
 const auto unknown=review(p,x);
 if(unknown.status!=Status::short_uncertain||!unknown.retain_lease||unknown.accepted!=2ULL)return false;
 x=t;x.used=3ULL;x.item[2].count=0ULL;
 if(review(p,x).status!=Status::short_uncertain)return false;
 x=t;x.item[6].outcome=Outcome::failed;
 const auto barrier=review(p,x);
 if(barrier.status!=Status::short_uncertain||!barrier.trailing_after_issue||barrier.first_issue!=6ULL)return false;
 x=t;x.used=MAX_EVENTS+1ULL;
 if(review(p,x).status!=Status::short_uncertain)return false;
 x=t;x.used=1ULL;x.item[0].file=44ULL;
 if(review(p,x).status!=Status::reject_binding)return false;
 x=t;x.used=3ULL;x.item[2].outcome=Outcome::not_dispatched;
 if(review(p,x).possible_mutation||review(p,x).status!=Status::short_missing)return false;
 Extent e{7ULL,9ULL};const Extent old=e;
 if(extent(-1LL,1LL,e)||e!=old||extent(0LL,0LL,e)||e!=old||
    extent(static_cast<I>(MAX_PAGES),1LL,e)||e!=old)return false;
 if(!extent(static_cast<I>(MAX_PAGES)-1LL,1LL,e)||e.end!=MAX_PAGES*PAGE)return false;
 return RELEASE_HOLD&&!NATIVE_QUALIFIED&&!NATIVE_IO_ENABLED;
}
static_assert(controls());
int test_population(U n,I first) noexcept {
 const Plan p{11ULL,22ULL,33ULL,first,static_cast<I>(n)};
 const Trace t=good(p);const auto r=review(p,t);
 if(r.status!=Status::candidate_only||r.accepted!=t.used||!r.retain_lease)return 10;
 for(U k=0ULL;k<t.used;++k){
  Trace x=t;x.used=k;const auto z=review(p,x);
  if(z.status!=(k<=2ULL?Status::short_missing:Status::short_uncertain)||z.accepted!=k)return 11;
  for(U mode=0ULL;mode<8ULL;++mode){
   x=t;auto& a=x.item[k];
   switch(mode){
    case 0ULL:a.file^=1ULL;break;
    case 1ULL:a.offset=-1LL;break;
    case 2ULL:a.before=-1LL;break;
    case 3ULL:a.after=-1LL;break;
    case 4ULL:a.count+=1ULL;break;
    case 5ULL:a.outcome=Outcome::unknown;break;
    case 6ULL:a.error_present=true;break;
    default:a.stage=static_cast<Stage>(99ULL);break;
   }
   const auto bad=review(p,x);
   if(bad.status!=Status::short_uncertain||bad.accepted!=k||
      bad.trailing_after_issue!=(k+1ULL<t.used)||!bad.retain_lease)return 12;
  }
  // Missing/failed write completion, malformed counts, barrier failure and
  // content mismatch each stop before accepting that event; input retained.
  x=t;x.item[k].outcome=Outcome::failed;
  if(review(p,x).accepted!=k||review(p,x).status!=Status::short_uncertain)return 13;
 }
 Trace x=t;x.item[3].difference=0ULL;
 if(review(p,x).status!=Status::short_uncertain||review(p,x).first_issue!=3ULL)return 14;
 return 0;
}
}
int main(){
 const U ns[]={1ULL,2ULL,13ULL,64ULL};
 for(U n:ns){
  const int a=test_population(n,13LL);if(a)return a;
  const int b=test_population(n,static_cast<I>(MAX_PAGES-n-1ULL));if(b)return b;
 }
 Page a{},b{};
 for(U j=0ULL;j<PAGE;++j){a.byte[j]=static_cast<B>((29ULL*j+73ULL+j/256ULL)%256ULL);b.byte[j]=a.byte[j];}
 if(first_difference(a,b)!=PAGE)return 20;
 for(U j=0ULL;j<PAGE;++j){
  b.byte[j]=static_cast<B>(static_cast<U>(b.byte[j])^1ULL);
  if(first_difference(a,b)!=j)return 21;
  b.byte[j]=a.byte[j];
 }
 return controls()?0:22;
}
