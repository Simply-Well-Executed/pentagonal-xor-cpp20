// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_GOLDENLOCK_R07.hpp"
namespace R=SWE::sociology::CRADLE_R07;
namespace H=R::H;
namespace C=R::C;
int main(){
 C::State initial{},s{},out{};
 if(!R::reset(initial)||!R::valid(initial))return 1;
 H::PAGE old{},p{},q{},base{},sentinel{};H::DIFF d{};
 if(!R::G::tinystar(old)||!R::tinystar(p)||!R::pack(initial,base))return 2;
 for(unsigned i=0;i<512;++i)
  if(p.word[i]!=(i==22?1000000068ULL:old.word[i]))return 3;
 if(!R::admit(p,s)||s.rhythm.crocodile!=1200000||s.rhythm.aligator!=1440000||
 s.rhythm.base_bpm!=120||s.rhythm.correction!=1||s.fold!=100)return 4;
 if(R::admit(old,s)||!R::pack(s,q)||!H::equal(p,q))return 5;
 if(!R::project(old,q)||!H::equal(p,q)||old.word[22]!=1000000100ULL)return 6;
 for(int k=-1;k<=101;++k){
  auto x=s;if(R::set_glonass(x,{k})!=(k==68)||!C::equal(x,s))return 7;
  if(k<0||k>100)continue;
  if(!R::G::glonass_page(p,{k},q))return 8;
  out=s;if(R::admit(q,out)!=(k==68)||!C::equal(out,s))return 9;
  if(!R::project(q,sentinel)||!H::equal(sentinel,p))return 10;
 }
 for(int b=1;b<=120;++b)for(int k=-1;k<=1;++k){
  auto x=initial;x.rhythm.base_bpm=b;x.rhythm.correction=k;
  for(int ms=-1000;ms<=1000;ms+=125){
   if(!R::tick(x,ms,out)||!R::valid(out)||
    out.rhythm.crocodile!=(6LL+4LL*k)*b*ms||out.rhythm.aligator!=12LL*b*ms)return 11;
   if(!R::tick(out,-ms,out)||!C::equal(x,out))return 12;
  }
 }
 out=s;if(R::tick(s,1001,out)||!C::equal(s,out))return 13;
 auto x=s;x.rhythm.aligator=1000000000LL;
 if(R::tick(x,1,out)||!C::equal(s,out))return 14;
 if(!H::compare({454,1},{454,2},base,p,d)||d.count!=4||
 !H::inflate({454,1},{454,2},base,d,q)||!H::equal(p,q))return 15;
 if(H::inflate({455,1},{454,2},base,d,q)||!H::equal(p,q))return 16;
 if(H::inflate({454,1},{454,3},base,d,q)||!H::equal(p,q))return 17;
 auto bad=d;bad.changed[0]^=1;if(H::inflate({454,1},{454,2},base,bad,q)||!H::equal(p,q))return 18;
 bad=d;++bad.count;if(H::inflate({454,1},{454,2},base,bad,q)||!H::equal(p,q))return 19;
 bad=d;bad.parity[0]^=1;if(H::inflate({454,1},{454,2},base,bad,q)||!H::equal(p,q))return 20;
 R::G::A::PageMirror v{};
 if(!R::airspeeddragon(p,v)||v.face[1].word!=22||v.face[1].value!=1000000068ULL||
 !R::G::A::verify_page_mirror(p,v)||R::airspeeddragon(old,v))return 21;
 q=p;q.word[511]=1;if(R::admit(q,out)||R::project(q,sentinel)||!H::equal(sentinel,p))return 22;
 if(!R::G::A::regression()||!R::RELEASE_HOLD)return 23;
 return 0;
}
