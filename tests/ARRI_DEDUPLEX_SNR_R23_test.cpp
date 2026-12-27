/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_DEDUPLEX_SNR_R23.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace D=SWE::ARRI_DEDUPLEX_SNR_R23;
namespace B=D::B;using S=D::Result;
constexpr D::Sample sample(unsigned i,D::U t,D::I s,D::I n) noexcept {
 return {i,7,1,2,3,t,i+1,4,true,s,n};
}
constexpr bool fixture() noexcept {
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return false;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,1,-1)!=S::PASS)return false;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;s.count=4;
 s.sample[0]=sample(0,10,-60000,-100000);
 s.sample[1]=sample(2,20,-40000,-70000);
 s.sample[2]=sample(3,15,-80000,-120000);
 s.sample[3]=sample(63,21,-20000,-100000);
 D::Report r{};
 if(D::project(m,s,3,r)!=S::PASS||r.visible!=15||r.hidden!=48||
 r.identities!=63||r.ranked!=3||r.rank[0]!=1||r.rank[1]!=3||r.rank[2]!=2||
 r.node[63].membership!=D::Membership::OUTSIDE||r.node[63].snr_mdb!=80000||
 r.stub[15].identities!=7||r.stub[15].leaves!=4||r.stub[15].outside!=1||
 r.stub[15].unknown!=6||r.node[1].snr_mdb!=40000)return false;
 s.sample[3].requested=1;
 if(D::project(m,s,3,r)!=S::REJECTED||r.hidden!=48)return false;
 s.sample[3].requested=63;s.sample[3].setup=5;
 if(D::project(m,s,3,r)!=S::REJECTED)return false;
 return B::valid(m);
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 B::Map m{};if(!B::initialize(7,1,1,-1,m)||
 B::children(m,2,1,1,-1)!=S::PASS||B::children(m,3,1,1,-1)!=S::PASS)return 2;
 unsigned checks=0;
 for(unsigned pattern=0;pattern<2187;++pattern){
  D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
  unsigned q=pattern,state[8]{};
  for(unsigned i=1;i<=7;++i){state[i]=q%3;q/=3;
   if(state[i])s.sample[s.count++]=sample(i,state[i]==1?10u:21u,-60000,-100000);
  }
  for(unsigned depth=0;depth<=2;++depth){
   D::Report r{};if(D::project(m,s,depth,r)!=S::PASS)return 3;
   unsigned total=0,counts[8]{};
   for(unsigned i=1;i<=7;++i){
    unsigned path[3]{},len=0;
    for(unsigned k=i;k;k/=2)path[len++]=k;
    unsigned owner=i;
    for(unsigned t=len;t>0;--t){
     const unsigned a=path[t-1];bool outside=true;
     for(unsigned j=1;j<=7;++j){
      unsigned k=j;while(k>a)k/=2;
      if(k==a&&state[j]!=2)outside=false;
     }
     if(len-t>=depth||outside){owner=a;break;}
    }
    if(r.node[i].owner!=owner)return 4;
    ++counts[owner];
   }
   for(unsigned i=1;i<=7;++i){if(counts[i]!=r.stub[i].identities)return 5;total+=counts[i];}
   if(total!=7||r.visible+r.hidden!=7)return 6;
   ++checks;
  }
 }
 return checks==6561?0:7;
}
