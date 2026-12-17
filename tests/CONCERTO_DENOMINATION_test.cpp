// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_DENOMINATION.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace D=C::DENOMINATION;
constexpr bool fixture(){
 const D::KIND kinds[]={D::KIND::QUARTERPHASE,D::KIND::MODEL_LUNAR32,D::KIND::QUARTER,
 D::KIND::YEARICLE,D::KIND::CIESTA,D::KIND::ISLAND,D::KIND::COMPRESSED,
 D::KIND::GREGORIAN_FIXED,D::KIND::YURGUL};
 const C::U lengths[]={8,32,96,384,384,768,60,365,1152};
 X::IDENTITY id{{1,2,3,4},5,6,X::ROLE::EVENT};
 X::BASIS basis{7,8,9,X::SCALE::LOGICAL_ELAPSED};
 constexpr C::U day=86400,fs=C::T::FS_PER_SECOND-1;
 for(unsigned i=0;i<9;++i){
  D::PERIOD p{kinds[i],10,11,9,i==8?3ULL:0ULL};C::U n=0;
  if(!D::days(p,n)||n!=lengths[i])return false;
  const C::T::CLOCK cases[]={{0,0},{0,1},{n*day-1,fs},{n*day,0},
   {n*day+1,fs},{~C::U(0),fs}};
  for(auto t:cases){
   X::RECORD r{id,basis,t,true},back{};
   D::VIEW v{};
   if(D::project(r,p,v)!=D::STATUS::EXACT||D::recover(v,back)!=D::STATUS::EXACT||
    D::verify(r,p,v)!=D::STATUS::EXACT||!X::same(t,back.elapsed))return false;
   auto bad=v;bad.day=n;
   if(D::recover(bad,back)!=D::STATUS::REJECTED||!X::same(t,back.elapsed))return false;
   bad=v;bad.period.revision++;
   if(D::verify(r,p,bad)!=D::STATUS::REJECTED)return false;
  }
 }
 D::PERIOD island{D::KIND::ISLAND,10,11,9,0},compressed{D::KIND::COMPRESSED,10,11,9,0};
 X::RECORD r{id,basis,{768*day,17},true};
 D::VIEW a{},b{},back{};
 if(D::project(r,island,a)!=D::STATUS::EXACT||a.cycle!=1||a.day)return false;
 if(D::convert(a,island,compressed,b)!=D::STATUS::EXACT||b.cycle!=12||b.day!=48||b.femtosecond!=17)return false;
 if(D::convert(b,compressed,island,back)!=D::STATUS::EXACT||D::verify(r,island,back)!=D::STATUS::EXACT)return false;
 auto wrong=compressed;wrong.protocol++;
 if(D::convert(a,island,wrong,b)!=D::STATUS::INCOMPARABLE||b.day!=48)return false;
 wrong=island;wrong.revision++;
 if(D::convert(a,wrong,compressed,b)!=D::STATUS::REJECTED)return false;
 D::PERIOD huge{D::KIND::YURGUL,10,11,9,~C::U(0)/384};
 if(D::project(r,huge,b)!=D::STATUS::EXACT||D::verify(r,huge,b)!=D::STATUS::EXACT)return false;
 huge.span++;
 if(D::project(r,huge,b)!=D::STATUS::REJECTED)return false;
 auto malformed=a;malformed.cycle=~C::U(0);
 X::RECORD unchanged=r;
 if(D::recover(malformed,unchanged)!=D::STATUS::HOLD||!X::same(unchanged.elapsed,r.elapsed))return false;
 r.present=false;r.elapsed={};
 return D::project(r,island,a)==D::STATUS::HOLD&&D::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
