#pragma once
// SPDX-License-Identifier: 0BSD
#include "KORACK_TRANSIENT_R24.hpp"
namespace milletstoned::lot36 {
namespace T=lot35;namespace L=lot34;namespace K=lot28;namespace O=lot26;
using Ratio=L::Ratio;using U=L::U;
using ExecutionRole=T::ExecutionRole;
inline constexpr auto CALCI_ROLE=ExecutionRole::shader,CALCU_ROLE=ExecutionRole::processor;
struct CAT {T::Bank bank{};L::Voltage voltage{};};
struct UZUMAKI {Ratio henries{};L::Current current{};};
struct DOG {Ratio coupling{};};
struct Storage {CAT cats[2]{};UZUMAKI coil{};};
struct Stored {L::Energy electric{},magnetic{},total{};};
constexpr bool storage(const Storage& s,Stored& out){
 Stored z{};T::BankResult a{},b{};Ratio square{},mag{};
 if(!T::bank(s.cats[0].bank,s.cats[0].voltage,a)||!T::bank(s.cats[1].bank,s.cats[1].voltage,b)||
 !K::positive(s.coil.henries)||!K::add(a.stored.joules,b.stored.joules,z.electric.joules)||
 !K::multiply(s.coil.current.amperes,s.coil.current.amperes,square)||!K::multiply(square,s.coil.henries,mag)||
 !K::multiply(mag,{1,2},z.magnetic.joules)||!K::add(z.electric.joules,z.magnetic.joules,z.total.joules))return false;
 out=z;return true;
}
enum class Mode {retaining,charging,discharging,awaited,protected_state};
struct State {Storage store{};T::ThermalState thermal{};U tick{};Mode mode=Mode::retaining;};
struct WORK {L::Energy useful{};bool load_present=false;};
struct TURNPIKE {L::Energy incoming{},outgoing{},loss{};};
struct Request {Mode mode{};Storage next{};DOG dog{};TURNPIKE transfer{};WORK work{};T::ThermalStep thermal{};U tick{};bool short_detected=false;L::Topology resistor=L::Topology::series;};
constexpr bool zero(Ratio x){return x.d&&x.n==0;}
constexpr bool bounded_unit(Ratio x){return x.d&&x.n<=x.d;}
constexpr bool admissible(const State& a,const Request& r){
 if(a.mode==Mode::protected_state||a.tick==~0ULL||r.tick!=a.tick+1||r.short_detected||
 !L::permitted(L::Component::resistor,r.resistor)||!bounded_unit(r.dog.coupling))return false;
 const auto in=r.transfer.incoming.joules,out=r.transfer.outgoing.joules,w=r.work.useful.joules,loss=r.transfer.loss.joules;
 if(!in.d||!out.d||!w.d||!loss.d)return false;
 if(r.mode==Mode::charging)return in.n&&zero(out)&&zero(w)&&r.dog.coupling.n;
 if(r.mode==Mode::discharging)return zero(in)&&out.n&&w.n&&r.work.load_present&&r.dog.coupling.n;
 if(r.mode==Mode::retaining||r.mode==Mode::awaited)return zero(in)&&zero(out)&&zero(w);
 return false;
}
// Loss is explicitly modeled as heat in this bounded laboratory only.
constexpr bool calci(const State& a,const Request& r,State& out){
 if(!admissible(a,r))return false;
 Stored old{},next{};Ratio available{},spent{},remain{},heat{},coupled{};
 if(!storage(a.store,old)||!storage(r.next,next)||!K::add(old.total.joules,r.transfer.incoming.joules,available)||
 !K::add(r.transfer.outgoing.joules,r.transfer.loss.joules,spent)||!T::subtract(available,spent,remain)||!O::equal(remain,next.total.joules)||
 !O::equal(r.transfer.outgoing.joules,r.work.useful.joules)||
 !K::multiply(r.thermal.input.watts,r.thermal.dt.seconds,heat)||!O::equal(heat,r.transfer.loss.joules))return false;
 // DOG is a declared abstract transfer fraction, not mutual inductance k physics.
 if(r.mode==Mode::charging){if(!K::multiply(r.transfer.incoming.joules,r.dog.coupling,coupled)||!T::subtract(r.transfer.incoming.joules,coupled,remain)||!O::equal(remain,r.transfer.loss.joules))return false;}
 if(r.mode==Mode::discharging){if(!K::multiply(spent,r.dog.coupling,coupled)||!O::equal(coupled,r.work.useful.joules))return false;}
 State z=a;z.store=r.next;z.tick=r.tick;z.mode=r.mode;
 if(!T::step(a.thermal,r.thermal,z.thermal))return false;
 out=z;return true;
}
constexpr bool calcu(const State& a,const Request& r,const State& z){
 if(!admissible(a,r)||z.tick!=r.tick||z.mode!=r.mode)return false;
 Stored old{},next{},requested{};Ratio left{},right{},tmp{},heat{},spent{},coupled{};
 if(!storage(a.store,old)||!storage(z.store,next)||!storage(r.next,requested)||
 !O::equal(next.electric.joules,requested.electric.joules)||!O::equal(next.magnetic.joules,requested.magnetic.joules)||
 !K::add(old.total.joules,r.transfer.incoming.joules,left)||!K::add(next.total.joules,r.work.useful.joules,tmp)||
 !K::add(tmp,r.transfer.loss.joules,right)||!O::equal(left,right)||!O::equal(r.transfer.outgoing.joules,r.work.useful.joules)||
 !K::multiply(r.thermal.input.watts,r.thermal.dt.seconds,heat)||!O::equal(heat,r.transfer.loss.joules))return false;
 if(r.mode==Mode::charging){if(!K::multiply(r.transfer.incoming.joules,r.dog.coupling,coupled)||!K::add(coupled,r.transfer.loss.joules,tmp)||!O::equal(tmp,r.transfer.incoming.joules))return false;}
 if(r.mode==Mode::discharging){if(!K::add(r.work.useful.joules,r.transfer.loss.joules,spent)||!K::multiply(spent,r.dog.coupling,coupled)||!O::equal(coupled,r.work.useful.joules))return false;}
 return T::calcu_step(a.thermal,r.thermal,z.thermal);
}
constexpr bool reconcile(const State& a,const Request& r,State& out){
 State z{};if(!calci(a,r,z)||!calcu(a,r,z))return false;out=z;return true;
}
// Explicit protection transition preserves storage and thermal evidence.
constexpr bool protect(const State& a,bool fault,State& out){
 if(!fault)return false;State z=a;z.mode=Mode::protected_state;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// Energy ledger only: no physical battery, RF waveform, mutual-inductance solver,
// current limit calibration, hardware actuation or automatic protection reset.
}
