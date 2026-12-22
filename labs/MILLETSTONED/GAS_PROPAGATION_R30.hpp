#pragma once
// SPDX-License-Identifier: 0BSD
#include "KORACK_R17.hpp"
namespace milletstoned::lot41 {
namespace K=lot28;namespace O=lot26;using Ratio=K::Ratio;using U=K::U;
inline constexpr unsigned CELLS=9;
enum class Boundary {original,padded};
struct Room{Ratio volume_m3{};Boundary boundary=Boundary::original;};
struct State{Ratio mass_mg[CELLS]{};Ratio reservoir_mg{};U tick{};};
struct Request{Ratio injection_mg{},advection{},diffusion{};bool reverse=false;U tick{};};
struct Face{Ratio forward{},backward{};};
struct Result{State next{};Face faces[CELLS-1]{};};
constexpr bool sub(Ratio a,Ratio b,Ratio& out){
 if(!a.d||!b.d)return false;U g=O::gcd(a.d,b.d),x{},y{},d{};
 return O::product(a.n,b.d/g,x)&&O::product(b.n,a.d/g,y)&&x>=y&&O::product(a.d,b.d/g,d)&&O::reduce({x-y,d},out);
}
constexpr bool le(Ratio a,Ratio b){int c=0;return O::compare(a,b,c)&&c<=0;}
constexpr bool total(const State& s,Ratio& out){
 Ratio z=s.reservoir_mg;if(!z.d)return false;
 for(auto m:s.mass_mg)if(!K::add(z,m,z))return false;out=z;return true;
}
constexpr bool admissible(const Room& room,const State& s,const Request& r){
 Ratio sum{},doubled{},budget{};
 return room.boundary==Boundary::original&&K::positive(room.volume_m3)&&s.tick!=~0ULL&&r.tick==s.tick+1&&
 total(s,sum)&&le(r.injection_mg,s.reservoir_mg)&&K::multiply(r.diffusion,{2,1},doubled)&&K::add(r.advection,doubled,budget)&&le(budget,{1,1});
}
// Equal-volume closed cells, explicit old-state fluxes; injection joins after transport.
constexpr bool calci(const Room& room,const State& s,const Request& r,Result& out){
 if(!admissible(room,s,r))return false;Result z{};z.next.tick=r.tick;
 for(unsigned i=0;i<CELLS-1;++i){
 Ratio a{},b{},extra{};if(!K::multiply(s.mass_mg[i],r.diffusion,a)||!K::multiply(s.mass_mg[i+1],r.diffusion,b))return false;
 if(!K::multiply(r.reverse?s.mass_mg[i+1]:s.mass_mg[i],r.advection,extra))return false;
 if(r.reverse){if(!K::add(b,extra,b))return false;}else if(!K::add(a,extra,a))return false;
 z.faces[i]={a,b};
 }
 for(unsigned i=0;i<CELLS;++i){
 Ratio leaving{0,1},entering{0,1},remain{};
 if(i&&(!K::add(leaving,z.faces[i-1].backward,leaving)||!K::add(entering,z.faces[i-1].forward,entering)))return false;
 if(i+1<CELLS&&(!K::add(leaving,z.faces[i].forward,leaving)||!K::add(entering,z.faces[i].backward,entering)))return false;
 if(!sub(s.mass_mg[i],leaving,remain)||!K::add(remain,entering,z.next.mass_mg[i]))return false;
 }
 const unsigned inlet=r.reverse?CELLS-1:0;
 if(!K::add(z.next.mass_mg[inlet],r.injection_mg,z.next.mass_mg[inlet])||!sub(s.reservoir_mg,r.injection_mg,z.next.reservoir_mg))return false;
 out=z;return true;
}
// Independent witness: directional coefficient identity, cell balance, total balance.
constexpr bool calcu(const Room& room,const State& s,const Request& r,const Result& z){
 if(!admissible(room,s,r)||z.next.tick!=r.tick)return false;
 Ratio combined{};if(!K::add(r.advection,r.diffusion,combined))return false;
 for(unsigned i=0;i<CELLS-1;++i){
 Ratio f{},b{};
 if(!K::multiply(s.mass_mg[i],r.reverse?r.diffusion:combined,f)||!K::multiply(s.mass_mg[i+1],r.reverse?combined:r.diffusion,b)||
 !O::equal(f,z.faces[i].forward)||!O::equal(b,z.faces[i].backward))return false;
 }
 for(unsigned i=0;i<CELLS;++i){
 Ratio lhs=z.next.mass_mg[i],rhs=s.mass_mg[i],depart{0,1};
 if(i&&(!K::add(lhs,z.faces[i-1].backward,lhs)||!K::add(rhs,z.faces[i-1].forward,rhs)||!K::add(depart,z.faces[i-1].backward,depart)))return false;
 if(i+1<CELLS&&(!K::add(lhs,z.faces[i].forward,lhs)||!K::add(rhs,z.faces[i].backward,rhs)||!K::add(depart,z.faces[i].forward,depart)))return false;
 if(i==(r.reverse?CELLS-1:0)&&!K::add(rhs,r.injection_mg,rhs))return false;
 if(!le(depart,s.mass_mg[i])||!O::equal(lhs,rhs))return false;
 }
 Ratio a{},b{},reservoir{};
 return K::add(z.next.reservoir_mg,r.injection_mg,reservoir)&&O::equal(reservoir,s.reservoir_mg)&&total(s,a)&&total(z.next,b)&&O::equal(a,b);
}
constexpr bool step(const Room& room,const State& s,const Request& r,Result& out){Result z{};if(!calci(room,s,r,z)||!calcu(room,s,r,z))return false;out=z;return true;}
constexpr bool concentration(const Room& room,const State& s,unsigned i,Ratio& out){
 Ratio v{};return room.boundary==Boundary::original&&i<CELLS&&K::positive(room.volume_m3)&&K::divide(room.volume_m3,{CELLS,1},v)&&K::divide(s.mass_mg[i],v,out);
}
// Exploratory smoothstep cumulative release, not universal gas propagation.
constexpr bool sigmoid(Ratio t,Ratio& out){
 if(!le(t,{1,1}))return false;Ratio t2{},t3{},a{},b{};
 return K::multiply(t,t,t2)&&K::multiply(t2,t,t3)&&K::multiply(t2,{3,1},a)&&K::multiply(t3,{2,1},b)&&sub(a,b,out);
}
constexpr bool sigmoid_witness(Ratio t,Ratio y){
 if(!le(t,{1,1})||!le(y,{1,1}))return false;Ratio rest{},factor{},square{},expected{};
 return sub({1,1},t,rest)&&K::multiply(rest,{2,1},factor)&&K::add(factor,{1,1},factor)&&K::multiply(t,t,square)&&K::multiply(square,factor,expected)&&O::equal(expected,y);
}
// Separate flexible-envelope bookkeeping: externally supplied volumes,
// no pressure/mechanics law and never a replacement room boundary.
struct Inflation{Ratio initial_volume_m3{},final_volume_m3{},initial_mass_mg{},added_mass_mg{},final_mass_mg{};};
constexpr bool inflation_witness(const Inflation& a){
 Ratio m{};return K::positive(a.initial_volume_m3)&&K::positive(a.final_volume_m3)&&le(a.initial_volume_m3,a.final_volume_m3)&&K::add(a.initial_mass_mg,a.added_mass_mg,m)&&O::equal(m,a.final_mass_mg);
}
inline constexpr bool PHYSICAL_QUALIFIED=false,RELEASE_HOLD=true;
}
