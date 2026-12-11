// SPDX-License-Identifier: 0BSD
#include "../shared/TOTUMKHAF.hpp"
namespace T=GLONASS::TOTUMKHAF;
bool fixture(){
 T::D::REGISTRY registry{};registry.catalog=1;registry.revision=2;registry.count=21;
 for(unsigned i=0;i<21;++i){auto& n=registry.node[i];n.identity={1,i+1,2};n.source={3,i+1,2};n.definition={4,i+1,2};n.family=static_cast<T::D::FAMILY>(i);n.kind=T::D::KIND::formal;}
 if(!T::D::valid(registry)||!T::mapping_fixture())return false;
 T::O::BOOLEANSTAR gate{};for(auto& s:gate.operand)s={T::O::S::OP::AND,true,true};
 for(unsigned r=0;r<2;++r){
  T::O::OMNI n{};for(unsigned q=0;q<4;++q)n.side[q]=T::O::build({q,r!=0});
  for(unsigned q=0;q<4;++q)for(unsigned a=1;a<=24;++a){
   auto family=T::axis(a).family;T::ROUTE p{a,{1,static_cast<unsigned>(family)+1,2},a,9,1+(a-1)%5,{q,r!=0}};
   T::RECEIPT w{};T::ROUTE restored{};
   if(T::build(registry,p,n,gate,w)!=T::STATUS::EXACT||T::recover(w,registry,p,n,gate,restored)!=T::STATUS::EXACT||!T::same(p,restored))return false;
   auto bad=w;bad.ping_slot=(bad.ping_slot+1)%24;
   if(T::recover(bad,registry,p,n,gate,restored)!=T::STATUS::CONTRADICTED||!T::same(p,restored))return false;
   bad=w;bad.node.source.record++;
   if(T::recover(bad,registry,p,n,gate,restored)!=T::STATUS::CONTRADICTED)return false;
   auto missing=gate;missing.operand[0].present=false;
   if(T::build(registry,p,n,missing,w)!=T::STATUS::HOLD)return false;
  }
 }
 return true;
}
int main(){return fixture()?0:1;}
