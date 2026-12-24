// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_AIRSPEEDRAGON_R05.hpp"
namespace A=SWE::sociology::CRADLE_R05;
namespace N=A::N;
namespace H=A::H;
int main(){
 N::MODEL m{},recovered{};m.generation=97;
 for(unsigned i=0;i<5;++i){
  auto& s=m.station[i];s.id=i+1;
  s.p={10+i,9,N::STATE::UNKNOWN};s.q={20+i,9,N::STATE::FAIL};
  s.pq={30+i,9,N::STATE::UNKNOWN};s.qq={40+i,9,N::STATE::FAIL};
  s.pp={50+i,9,N::STATE::UNKNOWN};s.qqpps={60+i,9,N::STATE::FAIL};
 }
 A::Mirror v{};
 if(!A::airspeeddragon(m,v)||v.generation!=97)return 1;
 for(unsigned i=0;i<5;++i){
  if(v.face[i].id!=5-i||v.face[i].q.source!=24-i||
   !A::same_station(v.face[i],m.station[4-i]))return 2;
 }
 if(!A::recover(v,recovered)||!A::same_model(m,recovered)||N::ready(recovered))return 3;
 auto bad=v;bad.face[4].id=5;
 if(A::recover(bad,recovered)||!A::same_model(m,recovered))return 4;
 bad=v;bad.generation=0;
 if(A::recover(bad,recovered)||!A::same_model(m,recovered))return 5;
 auto invalid=m;invalid.station[2].p.state=static_cast<N::STATE>(99);
 if(A::airspeeddragon(invalid,v)||v.face[0].id!=5)return 6;
 H::PAGE p{},historical{},base{},out{};H::DIFF d{};
 if(!A::tinystar(p)||!A::R::starscream(historical)||!H::equal(p,historical))return 7;
 if(!A::C::pack(A::C::State{},base)||!H::compare({454,1},{454,2},base,p,d)||d.count!=5)return 8;
 A::PageMirror pm{};
 if(!A::page_mirror(p,pm)||!A::verify_page_mirror(p,pm))return 9;
 const unsigned pos[5]={23,22,16,15,14};
 const H::U expected[5]={1000000100,1000000100,1000000120,1001440000,1001200000};
 for(unsigned i=0;i<5;++i)if(pm.face[i].word!=pos[i]||pm.face[i].value!=expected[i]||
 ((d.changed[pos[i]/64]>>(pos[i]%64))&1ULL)==0)return 10;
 pm.face[0].value^=1;
 if(A::verify_page_mirror(p,pm)||!H::equal(p,historical))return 11;
 if(!H::inflate({454,1},{454,2},base,d,out)||!H::equal(out,p))return 12;
 return 0;
}
