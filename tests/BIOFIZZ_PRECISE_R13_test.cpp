/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PRECISE_R13.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PRECISE_R13;namespace T=P::T;namespace V=P::V;namespace B=P::B;
constexpr bool fixture(){
 P::Ledger l({1,1,1,8});T::Request q{1,1,1,1,1,{1,2,3},{10,20},6};
 constexpr int values[]={30,24,36,23,37};
 constexpr P::Verdict want[]={P::Verdict::BULLSEYE,P::Verdict::BULLHORN,P::Verdict::BULLHORN,P::Verdict::MISS,P::Verdict::MISS};
 P::Entry e{};
 for(unsigned i=0;i<5;++i){
  q.ticket=i+1;
  if(l.stage(q)!=P::Status::PASS||!l.read(i,e)||e.verdict!=P::Verdict::pending)return false;
  const T::Observation o{1,1,q.ticket,1,1,3,true,values[i]};
  if(l.observe(o)!=P::Status::PASS||l.observe(o)!=P::Status::REJECTED||!l.read(i,e)||e.verdict!=want[i]||!P::audit(e))return false;
 }
 q.ticket=6;if(l.stage(q)!=P::Status::PASS||l.observe({1,1,6,1,1,3,false,0})!=P::Status::PASS)return false;
 q.ticket=7;if(l.stage(q)!=P::Status::PASS||l.cancel(1,1,7)!=P::Status::PASS)return false;
 q.ticket=8;if(l.stage(q)!=P::Status::PASS)return false;
 P::Summary s{};if(!l.audit(s)||s.staged!=8||s.bullseye!=1||s.bullhorn!=2||s.miss!=2||s.unobserved!=1||s.cancelled!=1||s.pending!=1||l.publish()!=P::Status::HOLD)return false;
 if(!l.read(0,e))return false;
 e.verdict=P::Verdict::BULLHORN;if(P::audit(e))return false;
 P::Verdict v=P::Verdict::pending;
 if(!P::classify(-1,2,1,v)||v!=P::Verdict::BULLHORN||
 !P::classify(0,2,0,v)||v!=P::Verdict::BULLSEYE||
 !P::classify(1,2,0,v)||v!=P::Verdict::MISS)return false;
 return !P::classify(0,0,6,v)&&v==P::Verdict::MISS;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 const B::Request q[3]={
 {1,1,B::Unit::usd,B::Axis::income_quintile,{{14563,24093,44033,5105,11657,25378,5498,9097,16989}},0},
 {2,1,B::Unit::usd,B::Axis::income_quintile,{{711,6248,27279,3445,5676,9771,5723,10127,26891}},0},
 {3,1,B::Unit::tenth_percentage_point,B::Axis::adult_income_quintile,{{337,284,183,247,252,216,182,202,225}},0}};
 constexpr unsigned tol[3]={5000,5000,5};
 constexpr unsigned horn[3]={1,1,1};
 for(unsigned i=0;i<3;++i){
  B::Preview p{};P::CrownReview r{};
  if(B::preview(q[i],p)!=B::Status::PASS||!P::review(q[i],p,tol[i],r)||r.summary.bullseye!=0||r.summary.bullhorn!=horn[i]||r.summary.miss!=2)return 2;
  if(!P::review(q[i],p,0,r)||r.summary.miss!=3)return 3;
 }
 V::Request v{1,1,{1,2,3},{1,2,3,4,5,7,8,9,10},511,1};P::TrendReview r{};
 if(!P::review(v,r)||r.summary.bullseye!=2||r.summary.bullhorn!=1)return 4;
 v.present=255;if(!P::review(v,r)||r.summary.unobserved!=1||r.summary.bullseye!=1)return 5;
 return 0;
}
