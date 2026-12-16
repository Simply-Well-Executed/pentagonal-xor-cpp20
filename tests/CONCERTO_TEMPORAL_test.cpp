// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_TEMPORAL.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
constexpr bool fixture(){
 X::IDENTITY id{{1,2,3,4},5,6,X::ROLE::EVENT};
 X::BASIS basis{7,8,9,X::SCALE::LOGICAL_ELAPSED};
 const C::T::CLOCK cases[]={{0,0},{0,1},{691199,999999999999999ULL},
 {691200,0},{2764800,0},{33177600,0},{66355200,0},{~C::U(0),999999999999999ULL}};
 for(auto elapsed:cases){
  X::RECORD r{id,basis,elapsed,true},back{};
  X::MODEL_VIEW v{};
  if(X::project(r,2,v)!=X::STATUS::EXACT||
   X::recover(v,back)!=X::STATUS::EXACT||
   X::verify(r,v)!=X::STATUS::EXACT||!X::same(elapsed,back.elapsed))return false;
  C::T::CLOCK check{};if(!C::recover(v.coordinate,check)||!X::same(check,elapsed))return false;
  auto wrong=v;wrong.identity.key.object=99;
  if(X::verify(r,wrong)!=X::STATUS::REJECTED)return false;
  wrong=v;wrong.coordinate.phase.period=4;
  if(X::recover(wrong,back)!=X::STATUS::REJECTED||!X::same(back.elapsed,elapsed))return false;
  GLONASS::TIMETHARVING::STAMP stamp{};
  if(X::stamp(r,stamp)!=X::STATUS::EXACT||
   X::bind(stamp,id,basis,back)!=X::STATUS::EXACT||!X::same(back.elapsed,elapsed))return false;
 }
 X::RECORD a{id,basis,{0,0},true},b=a;
 int order=99;b.elapsed.femtoseconds=1;
 if(X::compare(a,b,order)!=X::STATUS::EXACT||order!=-1)return false;
 b.basis.origin=99;
 if(X::compare(a,b,order)!=X::STATUS::INCOMPARABLE||order!=-1)return false;
 b=a;b.identity.role=X::ROLE::OBSERVATION;
 if(X::compare(a,b,order)!=X::STATUS::INCOMPARABLE)return false;
 b=a;b.present=false;
 if(X::compare(a,b,order)!=X::STATUS::HOLD)return false;
 b.elapsed.femtoseconds=1;
 if(X::assess(b)!=X::STATUS::REJECTED)return false;
 b=a;b.elapsed.femtoseconds=C::T::FS_PER_SECOND;
 if(X::assess(b)!=X::STATUS::REJECTED)return false;
 X::MODEL_VIEW v{};
 if(X::project(a,0,v)!=X::STATUS::REJECTED||v.identity.source)return false;
 return X::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
