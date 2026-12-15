// SPDX-License-Identifier: 0BSD
#include "../shared/SCIENCE_OBJECT_QJECTS.hpp"
namespace S=GLONASS::SCIENCE_OBJECT;
namespace C=S::CUSTODY;
namespace P=S::P;
namespace Q=C::Q;
constexpr bool fixture(){
 S::MEMBER m[4]{};
 S::WITNESS w[4]{};
 for(unsigned i=0;i<4;++i){
  m[i].id=i+1;m[i].source=10+i;m[i].revision=1;m[i].extent=i+1;
  m[i].role=static_cast<S::ROLE>(i);m[i].digest_present=true;
  m[i].digest.bytes[0]=static_cast<unsigned char>(i+1);
  w[i]={m[i].id,m[i].source,m[i].revision,m[i].extent,m[i].digest,true};
 }
 m[2].digest_present=false;w[1].present=false;w[3].digest.bytes[0]^=1;
 S::OBJECT<3> o{};
 if(!S::bind<3>({1,2,1},S::KIND::EXPERIMENT,m,o)||o.group.map.extent!=10)return false;
 for(S::U i=0;i<10;++i){
  P::LOCATION l{};S::U restored=99;
  if(!P::route(o.group,i,l)||!P::restore(o.group,l,restored)||restored!=i)return false;
 }
 C::REPORT<3> r{};
 if(!C::inspect(o,w,true,r)||r.account.accepted!=1||r.account.quarentines!=1||
 r.account.quagmires!=1||r.account.quandries!=1||r.account.variance()!=3)return false;
 C::SUMMARY s[3]{};
 if(!C::summarize(r,s[0]))return false;
 s[1]={{1,3,1},{4,4,0,0,0},true};
 s[2]={{1,4,1},{4,0,1,1,2},true};
 Q::RANK rank[3]{};
 if(!C::rank<2>(s,rank)||rank[0].source!=2||rank[1].source!=0||rank[2].source!=1)return false;
 s[2].key={1,2,2};if(C::rank<2>(s,rank))return false;
 r.complete=false;if(C::summarize(r,s[0]))return false;
 m[1].id=m[0].id;if(S::bind<3>({1,2,2},S::KIND::LAB,m,o))return false;
 return !C::SCIENTIFIC_VALIDATION;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
