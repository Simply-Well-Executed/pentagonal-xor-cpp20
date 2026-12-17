// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_ROSTER.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
namespace R=P::ROSTER;
int main(){
 if(!R::unique()||R::automatic_count!=60)return 1;
 for(P::U j=1;j<=R::automatic_count+1;++j){
  const auto id=j<=R::automatic_count?j:R::manual_id;
  for(P::U p=1;p<=2;++p){
   char label[128]{};unsigned n=0;
   for(const char* s=R::name(id);*s;++s){if(n>=119)return 2;label[n++]=*s;}
   for(const char* s=p==1?"_pass01":"_pass02";*s;++s)label[n++]=*s;
   P::U observed=0,pass=0;
   if(!R::identify(label,observed,pass)||observed!=id||pass!=p)return 3;
  }
 }
 P::U id=99,pass=99;
 if(R::identify("CGMPX_test_pass03",id,pass)||id!=99||pass!=99)return 4;
 if(!R::match(1,1,"CGMPX_test_pass01")||R::name(0)||R::name(100))return 5;
 P::H::Digest a{},b{};
 if(!R::digest(a)||!R::digest(b)||!P::present(a)||!P::H::equal(a,b))return 6;
 return 0;
}
