/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_MOSFETTING_R01.hpp"
namespace M=GLONASS::BIOFIZZ::MOSFETTING_R01;
namespace B=M::B;
using M::L;
constexpr M::A_SEED seed{1,2,3,4,5};
bool negative(){
 M::PROFILE p{seed,M::TOPOLOGY::BRIDGE,12000,1000,700,50};
 M::SAMPLE s{};
 if(!M::rectify(B::MODE::GOLDEN,p,-1000,s)||s.output_mV!=0||s.residual_mV!=1000||
    s.path!=0||!M::pipi(p,-1000,s))return false;
 L x=99;auto bad=s;bad.residual_mV=12001;
 if(M::reconstruct(p,bad,x)||x!=99)return false;
 bad=s;bad.sign=M::SIGN::ZERO;
 if(M::reconstruct(p,bad,x)||x!=99)return false;
 bad=s;bad.path=10;if(M::reconstruct(p,bad,x)||x!=99)return false;
 auto stale=p;++stale.A.generation;if(M::reconstruct(stale,s,x)||x!=99)return false;
 bad=s;if(M::rectify(B::MODE::GOLDEN,p,12001,bad)||!M::same(bad,s))return false;
 auto invalid=p;invalid.resistance_ohm=0;
 if(M::rectify(B::MODE::VAMPIRE,invalid,0,bad)||!M::same(bad,s))return false;
 M::STATISTICS st{};st.output_Hz=99;
 if(M::ideal(p,st)||st.output_Hz!=99)return false;
 if(!M::rectify(B::MODE::GOLDEN,p,1400,s)||s.output_mV||s.path||
    !M::rectify(B::MODE::GOLDEN,p,1401,s)||s.output_mV!=1||s.path!=5)return false;
 return true;
}
int main(){
 unsigned cases=0,on=0,off=0,zero=0,stats=0;
 constexpr L drops[]={0,700,2000},peaks[]={1000,12000,24000},loads[]={1,1000,1000000},
 frequencies[]={1,50,60,1000};
 for(unsigned t=0;t<3;++t)for(L drop:drops)for(L peak:peaks)for(L r:loads){
  const M::PROFILE p{seed,static_cast<M::TOPOLOGY>(t),peak,r,drop,50};
  for(L x=-peak;x<=peak;x+=100){
   M::SAMPLE g{},v{};L restored=99999;
   const L k=(t==2?2:1)*drop;
   const L a=x<0?-x:x,expected=(t==0&&x<0)||a<=k?0:a-k;
   const unsigned path=expected?(t==2?(x>0?5u:10u):(x>0?1u:2u)):0u;
   if(!M::rectify(B::MODE::GOLDEN,p,x,g)||!M::rectify(B::MODE::VAMPIRE,p,x,v)||
      !M::same(g,v)||!M::reconstruct(p,v,restored)||restored!=x||!M::pipi(p,x,v)||
      g.output_mV!=expected||g.path!=path||g.residual_mV!=a-expected||
      g.load_current_num!=expected||g.source_current_num!=(x<0?-expected:expected)||
      g.load_power_num!=expected*expected||g.diode_power_num!=k*expected||
      g.source_power_num!=a*expected||g.source_power_num!=g.load_power_num+g.diode_power_num)return 1;
   ++cases;if(expected)++on;else ++off;if(!x)++zero;
  }
 }
 for(unsigned t=0;t<3;++t)for(L peak:peaks)for(L r:loads)for(L f:frequencies){
  const M::PROFILE p{seed,static_cast<M::TOPOLOGY>(t),peak,r,0,f};
  M::STATISTICS s{};M::INTERVAL v{};const bool full=t!=0;
  if(!M::ideal(p,s)||!M::dc_bounds(p,v)||
     s.mean_pi_num!=(full?2*peak:peak)||s.square_num!=peak*peak||
     s.square_den!=(full?2:4)||s.ripple_pi_den!=(full?8:4)||
     s.efficiency_num!=s.ripple_pi_den||s.diode_mean_pi_num!=peak||
     s.diode_square_num!=peak*peak||s.diode_square_den!=4||
     s.piv_mV!=(t==1?2*peak:peak)||s.output_Hz!=(full?2*f:f)||
     s.harmonic_num!=(full?2:0)||s.harmonic_den!=(full?3:0)||
     v.lo.n!=s.mean_pi_num*1000000||v.hi.n!=v.lo.n||
     v.lo.d!=3141593||v.hi.d!=3141592||v.lo.d<=v.hi.d)return 2;
  ++stats;
 }
 return cases==20061&&on==15243&&off==4818&&zero==81&&stats==108&&
        M::fixture()&&negative()&&M::RELEASE_HOLD?0:3;
}
