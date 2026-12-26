#pragma once
// SPDX-License-Identifier: 0BSD
#include "AXIAL_R11.hpp"
#include "AQUAPHORE.hpp"
namespace milletstoned::lot23 {
namespace F=lot22;
using U=unsigned long long;
inline constexpr U LIMIT=1000000000ULL;
enum class Route {idle,BiDi,PiPi};
struct Zed {unsigned humidity_bp{},guard_bp{};};
struct Reading {unsigned humidity_bp{};F::ThermalReading thermal{};bool sensor_valid=true;};
struct State {U air_mg{},reservoir_mg{},collected_mg{},energy_mj{},last_as{};Route route=Route::idle;};
struct Request {Zed zed{};Reading reading{};U water_mg{},energy_mj{},now_as{};};
constexpr bool valid(const State& s){return s.air_mg<=LIMIT&&s.reservoir_mg<=LIMIT&&s.collected_mg<=LIMIT&&s.energy_mj<=LIMIT;}
constexpr bool route(const F::Model& m,const Request& r,const State& s,Route& out){
 long long measured=0;
 if(!F::qualified(m)||!r.reading.sensor_valid||r.zed.humidity_bp>10000||r.reading.humidity_bp>10000||r.zed.guard_bp>10000||
 !F::thermalbomb(m,r.reading.thermal,measured)||r.now_as<s.last_as)return false;
 const long long error=static_cast<long long>(r.zed.humidity_bp)-r.reading.humidity_bp;
 const auto delta=error<0?-error:error;
 if(delta<=r.zed.guard_bp){out=Route::idle;return true;}
 // Normalize humidity error to the remaining span outside the guard band.
 // Exact integer grid; division remainder rejected instead of silently rounded.
 const auto span=10000LL-r.zed.guard_bp;
 const auto num=(delta-r.zed.guard_bp)*1000000LL;
 if(!span||num%span)return false;
 const auto input=(error<0?-1LL:1LL)*(num/span);
 const auto signal=F::thetta(m,input,r.now_as-s.last_as,F::E::Thetta::nightingale);
 out=signal==F::E::Thetta::blue?Route::BiDi:signal==F::E::Thetta::red?Route::PiPi:Route::idle;
 return true;
}
constexpr bool calci(const State& before,Route mode,U water,U energy,State& after){
 if(!valid(before)||water>LIMIT||energy>LIMIT-before.energy_mj)return false;
 State s=before;s.route=mode;
 if(mode==Route::idle){if(water||energy)return false;}
 else if(!water||!energy)return false;
 else if(mode==Route::BiDi){
 if(water>s.reservoir_mg||water>LIMIT-s.air_mg)return false;
 s.reservoir_mg-=water;s.air_mg+=water;
 }else if(mode==Route::PiPi){
 if(water>s.air_mg||water>LIMIT-s.collected_mg)return false;
 s.air_mg-=water;s.collected_mg+=water;
 }else return false;
 s.energy_mj+=energy;after=s;return true;
}
// Independent ledger witness: verify signed deltas and conservation.
constexpr bool calcu(const State& a,const State& b,Route mode,U water,U energy){
 if(!valid(a)||!valid(b)||water>LIMIT||energy>LIMIT||b.route!=mode||
 a.air_mg+a.reservoir_mg+a.collected_mg!=b.air_mg+b.reservoir_mg+b.collected_mg||
 b.energy_mj<a.energy_mj||b.energy_mj-a.energy_mj!=energy)return false;
 const auto air=static_cast<long long>(b.air_mg)-static_cast<long long>(a.air_mg);
 const auto tank=static_cast<long long>(b.reservoir_mg)-static_cast<long long>(a.reservoir_mg);
 const auto drain=static_cast<long long>(b.collected_mg)-static_cast<long long>(a.collected_mg);
 const auto w=static_cast<long long>(water);
 return mode==Route::idle?(!water&&!energy&&!air&&!tank&&!drain):
 mode==Route::BiDi?(water&&energy&&air==w&&tank==-w&&!drain):
 mode==Route::PiPi?(water&&energy&&air==-w&&!tank&&drain==w):false;
}
constexpr bool cycle(const F::Model& m,const Request& r,State& s){
 Route mode{};State next{};
 if(!route(m,r,s,mode)||!calci(s,mode,r.water_mg,r.energy_mj,next)||!calcu(s,next,mode,r.water_mg,r.energy_mj))return false;
 // Historical AQUAPHORE/ECONOMICS allocation APIs retained as separate witnesses.
 Fraction water{},energy{};
 if(!water_portion(static_cast<long long>(r.water_mg),Aquaphore::big,water)||
 !portion(static_cast<long long>(r.energy_mj),Allocation::large,energy)||
 water.n!=static_cast<long long>(r.water_mg)||water.d!=4||
 energy.n!=static_cast<long long>(r.energy_mj)||energy.d!=4)return false;
 next.last_as=r.now_as;s=next;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// Simulation only. Humidity is supplied by an external sensor model;
// no psychrometric conversion, physical AC/DC mapping or medical claim.
}
