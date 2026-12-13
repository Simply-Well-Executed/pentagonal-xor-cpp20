// SPDX-License-Identifier: 0BSD
#include "../shared/SUMINSTAR_REGULAR.hpp"
namespace S=GLONASS::SUMINSTAR;
namespace R=S::REGULAR;
constexpr bool events(){
 R::MACHINE m{};
 const R::TERM product[]={{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::PRODUCT,0,1}};
 const unsigned good[]={2,1},bad[]={1,2},prefix[]={3,2,1};
 if(!R::compile(product,3,m)||R::recognize(m,good,2)!=R::RESULT::MATCH||
 R::recognize(m,bad,2)!=R::RESULT::NO_MATCH||
 R::recognize(m,prefix,3)!=R::RESULT::NO_MATCH||
 R::recognize(m,prefix,3,false)!=R::RESULT::MATCH)return false;
 const R::TERM repeat[]={{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::REPEAT,0,1}};
 if(!R::compile(repeat,3,m))return false;
 const unsigned base[]={2},many[]={2,1,1,1},invalid[]={16};
 if(R::recognize(m,base,1)!=R::RESULT::MATCH||R::recognize(m,many,4)!=R::RESULT::MATCH||
 R::recognize(m,nullptr,0)!=R::RESULT::NO_MATCH||R::recognize(m,invalid,1)!=R::RESULT::HOLD)return false;
 const R::TERM choice[]={{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::UNION,0,1}};
 if(!R::compile(choice,3,m))return false;
 // Independent direct oracle for all words of length 1..5 over alphabet 0..2.
 for(unsigned n=1,p=3;n<=5;++n,p*=3)for(unsigned q=0;q<p;++q){
  unsigned d[5]{},v=q;for(unsigned i=0;i<n;++i){d[i]=v%3;v/=3;}
  const bool expected=n==1&&(d[0]==1||d[0]==2);
  if((R::recognize(m,d,n)==R::RESULT::MATCH)!=expected)return false;
 }
 const R::TERM malformed[]={{R::OP::PRODUCT,0,0}};
 return !R::compile(malformed,1,m)&&R::recognize(m,base,1)==R::RESULT::MATCH;
}
constexpr bool index(){
 S::ROW r[]={{{9,7,6,12,17},1,1,1,-500,-490,1,true},
 {{9,7,6,10,11},1,1,2,-500,-490,1,true},
 {{6,4,4,10,0},1,1,3,0,0,0,false}};
 R::SEARCH<3> x{};
 if(!x.load(r,3)||x.load(r,3))return false;
 for(unsigned d=1;d<=11;++d){
  auto q=S::phaeser(r[0],d);auto range=x.find(q);
  if(!range.ready||range.last-range.first!=(d<=3?2u:1u))return false;
  for(unsigned p=range.first;p<range.last;++p){S::ROW out{};if(!x.get(p,out)||!S::matches(out,q))return false;}
 }
 for(unsigned p=0;p<3;++p){unsigned slot=99,back=99;if(!x.qaeser1(p,slot)||!x.qaeser2(slot,back)||p!=back)return false;}
 return S::applicable(r[0],-500)&&!S::applicable(r[0],-490)&&!S::applicable(r[2],0);
}
static_assert(events());
static_assert(index());
int main(){return events()&&index()?0:1;}
