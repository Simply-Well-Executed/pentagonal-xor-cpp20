// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_GREGORIAN.hpp"
namespace C=GLONASS::CONCERTO;
namespace G=C::GREGORIAN;
namespace X=C::TEMPORAL;
constexpr bool boundaries(){
 if(G::leap(1900)||!G::leap(2000)||G::leap(2100)||!G::leap(2400))return false;
 C::U n=99;
 if(!G::ordinal({1,1,1},n)||n!=0)return false;
 if(!G::ordinal({401,1,1},n)||n!=146097)return false;
 if(!G::ordinal({1970,1,1},n)||n!=719162)return false;
 if(!G::ordinal({2000,1,1},n)||n!=730119)return false;
 if(G::ordinal({1900,2,29},n)||n!=730119)return false;
 if(G::valid(G::DATE{0,1,1})||G::valid(G::DATE{2026,13,1})||
 G::valid(G::DATE{2026,4,31}))return false;
 G::DATE d{};if(!G::date(~C::U(0),d)||!G::ordinal(d,n)||n!=~C::U(0))return false;
 X::IDENTITY id{{1,2,3,4},5,6,X::ROLE::EVENT};
 X::BASIS basis{7,8,9,X::SCALE::LOGICAL_ELAPSED};
 G::EPOCH e{basis,{2000,2,28},10,11};
 const C::T::CLOCK cases[]={{0,0},{86399,999999999999999ULL},
 {86400,0},{172800,1},{146097ULL*86400,0},{~C::U(0),999999999999999ULL}};
 for(auto elapsed:cases){
  X::RECORD r{id,basis,elapsed,true},back{};
  G::VIEW v{};
  if(G::project(r,e,v)!=G::STATUS::EXACT||G::recover(v,back)!=G::STATUS::EXACT||
 G::verify(r,e,v)!=G::STATUS::EXACT||!X::same(elapsed,back.elapsed))return false;
  auto wrong=v;wrong.epoch.revision++;
  if(G::verify(r,e,wrong)!=G::STATUS::REJECTED)return false;
 }
 X::RECORD r{id,basis,{86400,0},true},back{};
 G::VIEW v{};
 if(G::project(r,e,v)!=G::STATUS::EXACT||!G::same(v.civil.date,{2000,2,29}))return false;
 auto wrong=v;wrong.civil.date={2000,2,27};
 if(G::recover(wrong,back)!=G::STATUS::REJECTED||back.present)return false;
 wrong=v;wrong.civil.second=86400;
 if(G::recover(wrong,back)!=G::STATUS::REJECTED||back.present)return false;
 auto other=e;other.basis.origin++;
 if(G::project(r,other,v)!=G::STATUS::INCOMPARABLE)return false;
 r.present=false;r.elapsed={};
 return G::project(r,e,v)==G::STATUS::HOLD&&G::RELEASE_HOLD;
}
static_assert(boundaries());
int main(){
 if(!boundaries())return 1;
 // Exhaust all days of one complete 400-year cycle at runtime.
 for(C::U j=0;j<G::CYCLE_DAYS;++j){
  G::DATE d{};C::U back=0;
  if(!G::date(j,d)||!G::ordinal(d,back)||back!=j)return 2;
 }
 return 0;
}
