// SPDX-License-Identifier: 0BSD
#include "../shared/INDEXTER.hpp"
namespace I=GLONASS::INDEXTER;
constexpr bool fixture() {
 I::INDEX<9> x{};
 constexpr I::ROW r[]={ {9,7,6,12,17},{6,4,4,10,0},{9,7,6,10,11},
 {9,7,6,12,13},{9,8,6,12,14},{9,7,7,12,15},{1,4,4,10,1} };
 for(auto v:r)if(!x.append(v))return false;
 if(x.append(r[0])||!x.seal()||!x.verify()||x.append({1,1,1,1,99}))return false;
 const I::QUERY q[]={I::phaeser1(r[0]),I::phaeser2(r[0]),I::phaeser3(r[0]),I::phaeser4(r[0]),I::phaeser5(r[0])};
 constexpr unsigned expected[]={5,4,3,2,1};
 for(unsigned d=0;d<5;++d){
  auto v=I::search(x,q[d]);if(v.status!=I::STATUS::READY||v.last-v.first!=expected[d])return false;
  for(unsigned j=v.first;j<v.last;++j)if(!I::matches(x.rows[x.order[j]],q[d]))return false;
 }
 auto absent=I::search(x,I::phaeser1({8,0,0,0,0}));if(absent.status!=I::STATUS::READY||absent.first!=absent.last)return false;
 for(unsigned j=0;j<x.count;++j){unsigned k=99,l=99;if(!I::qaeser1(x,j,k)||!I::qaeser2(x,k,l)||l!=j)return false;}
 I::WITNESS w[5]{};if(I::booleanstar(w).status!=I::STATUS::HOLD)return false;
 for(auto& v:w)v={true,true};
 if(I::booleanstar(w).status!=I::STATUS::READY)return false;
 for(unsigned j=0;j<5;++j){w[j].value=false;if(I::booleanstar(w).status!=I::STATUS::REJECTED)return false;w[j].value=true;}
 x.order[1]=x.order[0];return !x.verify();
}
static_assert(fixture());
int main(){return fixture()?0:1;}
