// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_GLONASS_R06.hpp"
namespace G=SWE::sociology::CRADLE_R06;
namespace H=G::H;
namespace C=G::C;
int main(){
 H::PAGE canonical{},modified{},restored{},baseline{};
 if(!G::tinystar(canonical)||!G::A::tinystar(baseline)||!H::equal(canonical,baseline))return 1;
 C::State s{};if(!C::unpack(canonical,s))return 2;
 for(int k=0;k<=100;++k){
  if(!G::glonass_page(canonical,{k},modified)||!C::unpack(modified,s))return 3;
  const auto radius=G::glonass_radius(G::glonass(s));
  if(G::glonass(s).percent!=k||radius.numerator!=100-k||radius.denominator!=100)return 4;
  if(s.rhythm.crocodile!=1200000||s.rhythm.aligator!=1440000||s.fold!=100)return 5;
  for(unsigned i=0;i<512;++i)
   if(modified.word[i]!=(i==22?1000000000ULL+H::U(k):canonical.word[i]))return 6;
  G::A::PageMirror mirror{};
  if(!G::airspeeddragon(modified,mirror)||!G::A::verify_page_mirror(modified,mirror)||
     mirror.face[1].word!=22||mirror.face[1].value!=1000000000ULL+H::U(k))return 7;
  if(!G::glonass_page(modified,{100},restored)||!H::equal(restored,canonical))return 8;
 }
 if(G::glonass_page(canonical,{-1},restored)||!H::equal(restored,canonical)||
 G::glonass_page(canonical,{101},restored)||!H::equal(restored,canonical))return 9;
 modified=canonical;modified.word[511]=1;
 if(G::glonass_page(modified,{0},restored)||!H::equal(restored,canonical))return 10;
 if(!G::A::regression()||!G::regression()||!G::RELEASE_HOLD)return 11;
 return 0;
}
