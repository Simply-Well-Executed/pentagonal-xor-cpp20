// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_BONVOYAGE.hpp"
namespace SWE::PHYSICS_LAB::GEOMTRY::LIGAR {
namespace B=::GLONASS::VERTEX23D::BONVOYAGE;
namespace Y=B::Y;
namespace R=B::R;
using I=Y::I; using U=Y::U;
inline constexpr U SECOND=1000000000000000ULL,DURATION=30*SECOND;
enum class MODE:unsigned { TREE=1,FERN,SPRUCE,SHRUB,MERIDIAN,STACK };
inline constexpr R::COLOR BLUE{12000,34000,54000},YELLOW{63000,47000,8000},
 GREEN{9000,35000,11000},LILAC{43000,30000,58000},WOOD{34000,15000,5000};
struct PART { B::PART primitive{}; MODE source{}; unsigned ray{}; };
struct FORM { PART parts[128]{}; unsigned count{}; bool valid=true; };
constexpr void ADD(FORM& f,Y::POINT c,Y::POINT e,R::COLOR color,MODE source,unsigned ray) noexcept {
 B::MESH witness{};
 if(f.count>=128||!B::ADD(witness,c,e,color)){f.valid=false;return;}
 f.parts[f.count++]={witness.parts[0],source,ray};
}
// Nine deterministic integer direction samples, approximate 40 degree spacing.
inline constexpr I DIR[9][2]={{100,0},{77,64},{17,98},{-50,87},{-94,34},{-94,-34},{-50,-87},{17,-98},{77,-64}};
template<MODE M> constexpr void PURE(FORM& f,I z,I scale=1) noexcept {
 static_assert(M==MODE::TREE||M==MODE::FERN||M==MODE::SPRUCE||M==MODE::SHRUB);
 constexpr R::COLOR color=M==MODE::TREE?BLUE:M==MODE::FERN?YELLOW:M==MODE::SPRUCE?GREEN:LILAC;
 if constexpr(M==MODE::TREE||M==MODE::SPRUCE)
  ADD(f,{0,0,z+5*scale},{scale,scale,5*scale},WOOD,M,9);
 for(unsigned k=0;k<9;++k){
  for(I g=1;g<=3;++g){
   I r=0,h=0,ex=scale,ez=scale;
   if constexpr(M==MODE::TREE){r=(g+2)*scale;h=(5+g*2)*scale;ex=2*scale;ez=2*scale;}
   if constexpr(M==MODE::FERN){r=g*3*scale;h=(g+1)*scale;ex=2*scale;ez=scale;}
   if constexpr(M==MODE::SPRUCE){r=(7-2*g)*scale;h=(g*3)*scale;ex=2*scale;ez=2*scale;}
   if constexpr(M==MODE::SHRUB){r=g*2*scale;h=(g+1)*scale;ex=2*scale;ez=2*scale;}
   ADD(f,{DIR[k][0]*r/100,DIR[k][1]*r/100,z+h},{ex,ex,ez},color,M,k);
  }
 }
}
template<MODE M> constexpr FORM BUILD() noexcept {
 FORM f{};
 if constexpr(M==MODE::MERIDIAN){PURE<MODE::SPRUCE>(f,0);PURE<MODE::SHRUB>(f,0);}
 else if constexpr(M==MODE::STACK){PURE<MODE::TREE>(f,0);PURE<MODE::SPRUCE>(f,10);PURE<MODE::SHRUB>(f,10);PURE<MODE::FERN>(f,20);}
 else PURE<M>(f,0);
 return f;
}
// Keep the exact elapsed fraction; only displayed integer geometry is quantized.
struct GROWTH { U numerator{},denominator=DURATION; bool valid=true; };
constexpr GROWTH TIME(U seconds,U fs) noexcept {
 if(fs>=SECOND)return {0,DURATION,false};
 return {seconds>=30?DURATION:seconds*SECOND+fs,DURATION,true};
}
constexpr I SCALE(I v,U n) noexcept {
 // Only bounded source geometry (abs <= 64) is admitted by SAMPLE.
 const bool neg=v<0; U mag=static_cast<U>(neg?-v:v);
 U a=mag*n,q=a/DURATION,r=a%DURATION;
 if(r>DURATION/2||(r==DURATION/2&&!(q&1)))++q;
 return neg?-static_cast<I>(q):static_cast<I>(q);
}
constexpr I EXTENT(I v,U n) noexcept { I x=SCALE(v,n);return x<1?1:x; }
template<MODE M> constexpr FORM SAMPLE(GROWTH t) noexcept {
 FORM f{};
 if(!t.valid||t.denominator!=DURATION||t.numerator>DURATION){f.valid=false;return f;}
 if(t.numerator==0){
  ADD(f,{0,0,2},{2,2,2},WOOD,M,9);
  ADD(f,{0,0,4},{3,3,1},YELLOW,M,10);return f;
 }
 auto full=BUILD<M>();
 if(!full.valid)return full;
 for(unsigned j=0;j<full.count;++j){
  auto p=full.parts[j];auto c=p.primitive.center,e=p.primitive.extent;
  Y::POINT extent{EXTENT(e.x,t.numerator),EXTENT(e.y,t.numerator),EXTENT(e.z,t.numerator)};
  I z=SCALE(c.z,t.numerator);if(z<extent.z)z=extent.z;
  ADD(f,{SCALE(c.x,t.numerator),SCALE(c.y,t.numerator),z},extent,p.primitive.color,p.source,p.ray);
 }
 return f;
}
struct PLANT { U id{}; MODE mode{}; Y::POINT anchor{}; FORM mesh{}; };
struct GROVE { PLANT plants[6]{}; GROWTH growth{}; bool valid=false; };
template<MODE M> constexpr PLANT PLANT_AT(unsigned index,GROWTH g) noexcept {
 return {static_cast<U>(index)+1,M,{(static_cast<I>(index%3)-1)*32,32+static_cast<I>(index/3)*32,0},SAMPLE<M>(g)};
}
constexpr GROVE DEFAULT_GROVE(U seconds,U fs) noexcept {
 auto t=TIME(seconds,fs);if(!t.valid)return {};
 GROVE g{{PLANT_AT<MODE::TREE>(0,t),PLANT_AT<MODE::FERN>(1,t),PLANT_AT<MODE::SPRUCE>(2,t),
 PLANT_AT<MODE::SHRUB>(3,t),PLANT_AT<MODE::MERIDIAN>(4,t),PLANT_AT<MODE::STACK>(5,t)},t,true};
 for(auto& p:g.plants)g.valid=g.valid&&p.mesh.valid;
 return g;
}
constexpr bool FIXTURES() noexcept {
 auto start=DEFAULT_GROVE(0,0),end=DEFAULT_GROVE(30,0),late=DEFAULT_GROVE(~U(0),0);
 if(!start.valid||!end.valid||!late.valid||DEFAULT_GROVE(0,SECOND).valid)return false;
 for(unsigned i=0;i<6;++i){
  if(start.plants[i].mesh.count!=2||end.plants[i].mesh.count<=2||
   start.plants[i].id!=end.plants[i].id||end.plants[i].mesh.count!=late.plants[i].mesh.count)return false;
 }
 return TIME(29,SECOND-1).numerator==DURATION-1&&TIME(30,0).numerator==DURATION;
}
static_assert(FIXTURES());
}
