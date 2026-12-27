/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_RATIONAL_D_R30.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace R=SWE::ARRI_RATIONAL_D_R30;namespace T=R::T;namespace B=R::B;namespace D=R::D;using S=R::Result;
int main(){
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 1;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 2;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<R::I>(i)-31};
 const R::Frame f{7,10,20,{0,0,0}};
 for(unsigned reverse=0;reverse<2;++reverse){
  R::Candidate c{};if(R::propose(m,s,q,f,reverse!=0,c)!=S::PASS)return 3;
  const auto& root=c.node[reverse?62:0];
  if(root.id!=1||!R::same(root.y,{-1,2})||!R::same(root.z,{-31,1024})||
   !R::same(root.xyz2,{263105,1048576}))return 4;
  R::Receipt r{};
  for(unsigned budget=0;budget<=63;++budget){
   const auto st=R::verify(m,s,q,f,c,budget,true,r);
   if(st!=(budget==63?S::PASS:S::HOLD)||r.checked!=budget||
    r.exit_authorized!=(budget==63)||r.publish_authorized||r.native_accepted||
    r.active!=63||r.retired!=1||r.custody!=64)return 5;
  }
  if(R::verify(m,s,q,f,c,63,false,r)!=S::HOLD||r.phase!=R::Phase::TOPAZ||r.exit_authorized)return 6;
  c.node[reverse?62:0].xyz2.n++;
  if(R::verify(m,s,q,f,c,63,true,r)!=S::REJECTED||r.exit_authorized)return 7;
 }
 R::Candidate c{};const R::Frame moved{7,11,20,{3,-5,7}};
 if(R::propose(m,s,q,moved,true,c)!=S::PASS)return 8;
 R::Receipt r{};if(R::verify(m,s,q,f,c,63,true,r)!=S::REJECTED)return 9;
 if(R::verify(m,s,q,moved,c,63,true,r)!=S::PASS||r.phase!=R::Phase::D_EXIT)return 10;
 return 0;
}
