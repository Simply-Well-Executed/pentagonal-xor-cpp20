/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TARGETTING_TR04_R12.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::BIOFIZZ::TARGETTING_TR04_R12;
constexpr bool fixture(){
 T::Ledger l({1,2,100,7});T::Request q{1,2,100,3,4,{1,2,3},{10,20},5};
 if(l.stage(q)!=T::Status::PASS||l.stage(q)!=T::Status::HOLD)return false;
 T::Entry e{};if(!l.read(0,e)||e.target.prediction!=30||e.target.lower!=25||e.target.upper!=35)return false;
 T::Observation o{1,2,100,3,4,3,true,32};auto bad=o;bad.generation=3;
 if(l.observe(bad)!=T::Status::REJECTED||l.observe(o)!=T::Status::PASS||l.observe(o)!=T::Status::REJECTED)return false;
 if(!l.read(0,e)||e.verdict!=T::Verdict::HIT||e.residual!=2)return false;
 for(unsigned i=1;i<=4;++i){
  q.ticket=100+i;o.ticket=q.ticket;
  constexpr int values[4]={25,35,24,36};o.value=values[i-1];
  if(l.stage(q)!=T::Status::PASS||l.observe(o)!=T::Status::PASS||!l.read(i,e))return false;
  if(e.verdict!=(i<=2?T::Verdict::HIT:T::Verdict::MISS))return false;
 }
 q.ticket=105;o.ticket=105;o.present=false;o.value=1;
 if(l.stage(q)!=T::Status::PASS||l.observe(o)!=T::Status::REJECTED)return false;
 o.value=0;if(l.observe(o)!=T::Status::PASS)return false;
 q.ticket=106;if(l.stage(q)!=T::Status::PASS||l.cancel(1,3,106)!=T::Status::REJECTED||l.cancel(1,2,106)!=T::Status::PASS)return false;
 q.ticket=107;if(l.stage(q)!=T::Status::HOLD||l.publish()!=T::Status::HOLD)return false;
 T::Summary s{};if(!l.audit(s)||s.staged!=7||s.hit!=3||s.miss!=2||s.unobserved!=1||s.cancelled!=1||s.pending!=0)return false;
 if(!l.read(0,e))return false;
 ++e.residual;if(T::audit(e))return false;
 --e.residual;++e.target.upper;if(T::audit(e))return false;
 return true;
}
constexpr bool fractional(){
 T::Request q{2,1,1,3,4,{0,2,5},{0,1},1};
 T::Target t{};if(!T::plan(q,t)||t.prediction!=5||t.denominator!=2||t.lower!=3||t.upper!=7)return false;
 T::Observation o{2,1,1,3,4,5,true,2};T::Entry e{};
 if(!T::score(t,o,e)||e.residual!=-1||e.verdict!=T::Verdict::HIT)return false;
 q.x[2]=2;return !T::plan(q,t)&&T::audit(t);
}
static_assert(fixture());static_assert(fractional());
int main(){
 if(!fixture()||!fractional())return 1;
 namespace B=T::B;
 const B::Request q{1,1,B::Unit::usd,B::Axis::income_quintile,{{14563,24093,44033,5105,11657,25378,5498,9097,16989}},123456789u};
 B::Preview p{};T::CrownReview r{};
 if(B::preview(q,p)!=B::Status::PASS||!T::review(q,p,0,r))return 2;
 if(r.row[0].residual!=20820||r.row[1].residual!=14338||r.row[2].residual!=8586)return 3;
 for(unsigned i=0;i<3;++i)if(r.row[i].verdict!=T::Verdict::MISS)return 4;
 p.publish_authorized=true;if(T::review(q,p,0,r)||r.row[0].residual!=20820)return 5;
 return 0;
}
