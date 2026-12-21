#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_DIMENSIONS_R16.hpp"
namespace milletstoned::lot28 {
namespace O=lot26;namespace T=lot25;using U=O::U;using Ratio=T::Ratio;
enum class Face:unsigned {THERMITE,TURNPIKE,SILVERHAND,COREAOAOAOA,KORACK};
struct Edge {unsigned a,b;};
inline constexpr Edge EDGES[]={{0,1},{1,2},{2,3},{3,0},{0,4},{1,4},{2,4},{3,4}};
inline constexpr unsigned FACES[5][4]={{0,1,4,4},{1,2,4,4},{2,3,4,4},{3,0,4,4},{0,3,2,1}};
constexpr bool topology(){
 unsigned count[8]{};
 for(unsigned f=0;f<5;++f){
 const unsigned n=f==4?4:3;
 for(unsigned i=0;i<n;++i){
 unsigned a=FACES[f][i],b=FACES[f][(i+1)%n];bool found=false;
 for(unsigned e=0;e<8;++e)if((EDGES[e].a==a&&EDGES[e].b==b)||(EDGES[e].a==b&&EDGES[e].b==a)){++count[e];found=true;}
 if(!found)return false;
 }}
 for(auto c:count)if(c!=2)return false;
 return 5-8+5==2;
}
static_assert(topology());
// Exact SI rational values. k: W/(m K), area: m^2, thickness: m.
constexpr bool multiply(Ratio a,Ratio b,Ratio& out){
 if(!a.d||!b.d)return false;
 U g=O::gcd(a.n,b.d);a.n/=g;b.d/=g;
 g=O::gcd(b.n,a.d);b.n/=g;a.d/=g;
 U n{},d{};return O::product(a.n,b.n,n)&&O::product(a.d,b.d,d)&&O::reduce({n,d},out);
}
constexpr bool divide(Ratio a,Ratio b,Ratio& out){return b.n&&b.d&&multiply(a,{b.d,b.n},out);}
constexpr bool add(Ratio a,Ratio b,Ratio& out){
 if(!a.d||!b.d)return false;
 const U g=O::gcd(a.d,b.d);U x{},y{},d{};
 if(!O::product(a.n,b.d/g,x)||!O::product(b.n,a.d/g,y)||x>~0ULL-y||!O::product(a.d,b.d/g,d))return false;
 return O::reduce({x+y,d},out);
}
struct Layer {Ratio conductivity{},area{},thickness{};};
struct Result {Ratio permeance{},conductance{},resistance{};};
constexpr bool positive(Ratio r){return r.n&&r.d;}
constexpr bool calci(const Layer& l,Result& out){
 if(!positive(l.conductivity)||!positive(l.area)||!positive(l.thickness))return false;
 Result z{};
 if(!divide(l.conductivity,l.thickness,z.permeance)||!multiply(z.permeance,l.area,z.conductance)||!divide({1,1},z.conductance,z.resistance))return false;
 out=z;return true;
}
constexpr bool calcu(const Layer& l,const Result& z){
 Ratio ka{},gl{},pl{},pg{},gr{};
 return positive(l.conductivity)&&positive(l.area)&&positive(l.thickness)&&positive(z.permeance)&&positive(z.conductance)&&positive(z.resistance)&&
 multiply(l.conductivity,l.area,ka)&&multiply(z.conductance,l.thickness,gl)&&O::equal(ka,gl)&&
 multiply(z.permeance,l.thickness,pl)&&O::equal(pl,l.conductivity)&&
 multiply(z.permeance,l.area,pg)&&O::equal(pg,z.conductance)&&
 multiply(z.conductance,z.resistance,gr)&&O::equal(gr,{1,1});
}
constexpr bool calculate(const Layer& l,Result& out){
 Result z{};if(!calci(l,z)||!calcu(l,z))return false;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
