// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_SOUP_BOOLEANSTAR.hpp"
namespace G=GLONASS::CONCERTO::GRAPHICS;
namespace S=G::STAR;
namespace R=GLONASS::CONCERTO::R;
int main(){
 G::Q a{},b{},expected{};
 if(R::make(false,1,1,a)!=R::STATE::EXACT||
 R::make(false,9,16,expected)!=R::STATE::EXACT||
 S::jaundis(3,a,b)!=G::STATUS::EXACT||
 R::cmp(b.numerator,expected.numerator)||R::cmp(b.denominator,expected.denominator))return 1;
 for(unsigned m=0;m<2187;++m){
  unsigned n=m;S::WITNESS w[7]{},back[7]{};bool missing=false,failed=false;
  for(unsigned i=0;i<7;++i){unsigned t=n%3;n/=3;w[i]={t!=0,t==2};missing|=t==0;failed|=t==1;}
  const auto r=S::qualify(w);S::fold(r.folded,back);
  for(unsigned i=0;i<7;++i)if(back[i].present!=w[i].present||back[i].value!=w[i].value)return 2;
  if(failed){if(r.seven.status!=S::B::STATUS::READY||r.seven.value)return 3;}
  else if(missing){if(r.seven.status!=S::B::STATUS::HOLD)return 4;}
  else if(r.seven.status!=S::B::STATUS::READY||!r.seven.value)return 5;
 }
 return S::RELEASE_HOLD&&!S::PHYSICAL_VALIDATED?0:6;
}
