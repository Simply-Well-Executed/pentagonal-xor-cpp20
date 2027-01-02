/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PRECISE_R13.hpp"
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32)
#error Native Windows MSVC only
#endif
#if TARGETTING_BITS == 32
#if !defined(_M_IX86) || defined(_M_X64)
#error Expected native x86 target
#endif
#elif TARGETTING_BITS == 64
#if !defined(_M_X64) || defined(_M_IX86)
#error Expected native AMD64 target
#endif
#else
#error Explicit TARGETTING_BITS required
#endif
namespace P=GLONASS::BIOFIZZ::PRECISE_R13;
namespace T=P::T;namespace B=P::B;
using W=T::W;using U=T::U;
static_assert(sizeof(void*)==(TARGETTING_BITS==32?4u:8u));
static_assert(sizeof(int)==4&&sizeof(unsigned)==4&&sizeof(long)==4);
static_assert(sizeof(W)==8&&sizeof(U)==8&&~0u==0xffffffffu&&~0ULL==0xffffffffffffffffULL);
static_assert(sizeof(T::Ledger)<65536&&sizeof(P::Ledger)<65536&&sizeof(B::Preview)<65536);
constexpr bool arithmetic() noexcept {
 // Same exact values on both pointer widths, including >INT32_MAX products.
 T::Request q{1,2,3,4,5,{-1000000,0,1000000},{-1000000,1000000},1000000};
 T::Target t{};if(!T::plan(q,t)||!T::audit(t)||t.denominator!=1000000LL||
    t.prediction!=3000000000000LL||t.lower!=2000000000000LL||t.upper!=4000000000000LL)return false;
 T::Observation o{1,2,3,4,5,1000000,true,-1000000};T::Entry e{};P::Entry z{};
 if(!T::score(t,o,e)||!P::refine(e,z)||!P::audit(z)||e.residual!=-4000000000000LL||
    z.verdict!=P::Verdict::MISS)return false;
 q.training[0]=1000000;q.training[1]=-1000000;o.value=1000000;
 if(!T::plan(q,t)||t.prediction!=-3000000000000LL||!T::score(t,o,e)||
    !P::refine(e,z)||e.residual!=4000000000000LL||z.verdict!=P::Verdict::MISS)return false;
 q.x[0]=0;q.x[1]=2;q.x[2]=5;q.training[0]=0;q.training[1]=1;q.tolerance=1;
 o.x=5;o.value=2;
 if(!T::plan(q,t)||t.prediction!=5||t.denominator!=2||!T::score(t,o,e)||
    !P::refine(e,z)||e.residual!=-1||z.verdict!=P::Verdict::BULLHORN)return false;
 q.x[2]=2;if(T::plan(q,t)||!T::audit(t)||t.prediction!=5)return false;
 q.x[2]=5;q.training[0]=1000001;if(T::plan(q,t)||t.prediction!=5)return false;
 return true;
}
constexpr bool lifecycle() noexcept {
 constexpr U last=~0ULL;
 P::Ledger l({1,2,last-3ULL,4});
 T::Request q{1,2,last-3ULL,3,4,{1,2,3},{10,20},5};
 constexpr int values[4]={30,25,35,36};
 constexpr P::Verdict expected[4]={P::Verdict::BULLSEYE,P::Verdict::BULLHORN,P::Verdict::BULLHORN,P::Verdict::MISS};
 for(unsigned i=0;i<4;++i){
  q.ticket=last-3ULL+static_cast<U>(i);
  if(l.stage(q)!=P::Status::PASS||l.stage(q)!=P::Status::HOLD)return false;
  T::Observation o{1,2,q.ticket,3,4,3,true,values[i]};
  if(l.observe(o)!=P::Status::PASS||l.observe(o)!=P::Status::REJECTED)return false;
  P::Entry e{};if(!l.read(i,e)||!P::audit(e)||e.verdict!=expected[i])return false;
 }
 P::Summary s{};
 if(!l.audit(s)||s.staged!=4||s.bullseye!=1||s.bullhorn!=2||s.miss!=1||
    l.publish()!=P::Status::HOLD||l.stage(q)!=P::Status::HOLD)return false;
 P::Ledger invalid({1,2,last,2});
 if(invalid.stage(q)!=P::Status::REJECTED)return false;
 P::Ledger other({1,2,1,2});q.ticket=1;
 if(other.stage(q)!=P::Status::PASS||other.observe({1,2,1,3,4,3,false,0})!=P::Status::PASS)return false;
 q.ticket=2;
 if(other.stage(q)!=P::Status::PASS||other.cancel(1,2,2)!=P::Status::PASS||!other.audit(s))return false;
 return s.unobserved==1&&s.cancelled==1&&s.bullseye==0&&s.bullhorn==0&&s.miss==0;
}
static_assert(arithmetic());static_assert(lifecycle());
int main(){
 if(!arithmetic()||!lifecycle())return 1;
 const B::Request q[3]={
 {1,1,B::Unit::usd,B::Axis::income_quintile,{{14563,24093,44033,5105,11657,25378,5498,9097,16989}},123456789u},
 {2,1,B::Unit::usd,B::Axis::income_quintile,{{711,6248,27279,3445,5676,9771,5723,10127,26891}},0},
 {3,1,B::Unit::tenth_percentage_point,B::Axis::adult_income_quintile,{{337,284,183,247,252,216,182,202,225}},387420488u}};
 constexpr W residual[3][3]={{20820,14338,8586},{30988,3728,24720},{-48,-41,3}};
 constexpr unsigned tolerance[3]={5000,5000,5};
 for(unsigned i=0;i<3;++i){
  B::Preview p{};P::CrownReview r{};
  if(B::preview(q[i],p)!=B::Status::PASS||!P::review(q[i],p,tolerance[i],r))return 2;
  if(r.summary.bullseye||r.summary.bullhorn!=1||r.summary.miss!=2)return 3;
  for(unsigned j=0;j<3;++j)if(r.row[j].source.residual!=residual[i][j]||!P::audit(r.row[j]))return 4;
  if(!P::review(q[i],p,0,r)||r.summary.miss!=3)return 5;
 }
 return 0;
}
