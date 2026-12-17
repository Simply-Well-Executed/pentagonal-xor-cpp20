// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_RATIONAL_PHASE.hpp"
namespace C=GLONASS::CONCERTO;
namespace X=C::TEMPORAL;
namespace P=C::RATIONAL_PHASE;
namespace D=C::DENOMINATION;
namespace R=C::R;
int main(){
 const C::DOMAIN domains[]={C::DOMAIN::MODEL_LUNAR32,C::DOMAIN::MODEL_YEAR384,
 C::DOMAIN::SYNODIC_REFERENCE,C::DOMAIN::TROPICAL_REFERENCE};
 X::IDENTITY id{{1,2,3,4},5,6,X::ROLE::EVENT};
 X::BASIS basis{7,8,9,X::SCALE::LOGICAL_ELAPSED};
 const C::T::CLOCK cases[]={{0,0},{0,1},{2764799,999999999999999ULL},
 {2764800,0},{768ULL*86400,17},{~C::U(0),999999999999999ULL}};
 for(auto domain:domains){
  P::PERIOD p{C::period(domain,10,9),11};
  for(auto t:cases){
   X::RECORD r{id,basis,t,true},back{};
   P::VIEW<8> v{};
   if(P::project(r,p,v)!=P::STATUS::EXACT||P::recover(v,back)!=P::STATUS::EXACT||
    P::verify(r,p,v)!=P::STATUS::EXACT||!X::same(t,back.elapsed))return 1;
   auto bad=v;bad.phase.approximate=!bad.phase.approximate;
   if(P::recover(bad,back)!=P::STATUS::REJECTED||!X::same(t,back.elapsed))return 2;
   bad=v;bad.period.revision++;
   if(P::verify(r,p,bad)!=P::STATUS::REJECTED)return 3;
  }
 }
 P::PERIOD p{C::period(C::DOMAIN::SYNODIC_REFERENCE,10,9),11};
 X::RECORD r{id,basis,{768ULL*86400,17},true},back{};
 P::VIEW<8> v{},again{};
 D::PERIOD compressed{D::KIND::COMPRESSED,12,13,9,0};D::VIEW d{};
 if(P::project(r,p,v)!=P::STATUS::EXACT||
 P::to_denomination(v,p,compressed,d)!=P::STATUS::EXACT||d.cycle!=12||d.day!=48||d.femtosecond!=17||
 P::from_denomination(d,compressed,p,again)!=P::STATUS::EXACT||P::verify(r,p,again)!=P::STATUS::EXACT)return 4;
 // Exactly half a femtosecond in an integer-period phase must reject.
 P::PERIOD fixed{C::period(C::DOMAIN::MODEL_LUNAR32,10,9),11};
 X::RECORD zero{id,basis,{0,0},true};
 if(P::project(zero,fixed,v)!=P::STATUS::EXACT)return 5;
 P::Q<8> period{},fs{},den{},one{};
 if(R::make(false,fixed.reference.numerator_seconds,1,period)!=R::STATE::EXACT||
 R::make(false,2*C::T::FS_PER_SECOND,1,fs)!=R::STATE::EXACT||
 R::product(period,fs,den)!=R::STATE::EXACT||
 R::make(false,1,1,one)!=R::STATE::EXACT||
 R::quotient(one,den,v.phase.fraction)!=R::STATE::EXACT)return 6;
 if(P::recover(v,back)!=P::STATUS::REJECTED||back.present)return 7;
 P::VIEW<1> tiny{};
 if(P::project(r,p,tiny)!=P::STATUS::HOLD||tiny.identity.source)return 8;
 return P::RELEASE_HOLD?0:9;
}
