/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_PRECISION_R03.hpp"
// Finite classical point-mass model. No physical infinity or infinite storage.
namespace GLONASS::FLOMOTION_INERTIA_R06 {
namespace P=FLOMOTION_PRECISION_R03;
using I=P::I;using U=P::U;using Status=P::Status;
inline constexpr unsigned max_steps=16;
inline constexpr I mass_max=100000,velocity_max=100000,impulse_max=20000000000LL;
inline constexpr I origin_max=1000000000000LL,position_max=1100000000000LL;
inline constexpr U time_max=1000000;
struct Vec {I x[3]{};};
constexpr bool bounded(Vec v,I cap) noexcept {
 for(unsigned k=0;k<3;++k)if(v.x[k]<-cap||v.x[k]>cap)return false;
 return true;
}
constexpr bool equal(Vec a,Vec b) noexcept {
 for(unsigned k=0;k<3;++k)if(a.x[k]!=b.x[k])return false;
 return true;
}
constexpr bool zero(Vec a) noexcept{return equal(a,{});}
constexpr U abs_component(I v) noexcept {
 return v<0?static_cast<U>(-(v+1))+1:static_cast<U>(v);
}
struct Segment {U duration_ms{};Vec impulse{};}; // impulse in g*mm/s
struct Input {
 U source{},protocol{},sample{};I mass_g{};
 Vec origin_um{},velocity_mm_s{};
 unsigned count{},significant{};
 Segment segment[max_steps]{};
};
struct State {
 U elapsed_ms{};
 Vec position_um{},velocity_mm_s{},momentum{};
 I twice_energy_nj{}; // 2*K, integer nanojoules
};
struct Witness {
 Segment input{};State before{},coast_end{},after{};
 I twice_work_nj{};
};
struct Report {
 Input input{};State initial{},final{};
 unsigned count{},zero_impulse_boundaries{};
 U elapsed_coast_ms{},peak_twice_energy_nj{},gross_impulse_l1{};
 Vec net_impulse{},displacement_um{};
 I net_twice_work_nj{};
 P::Decimal initial_energy{},final_energy{},peak_energy{};
 Witness step[max_steps]{};
};
constexpr bool valid(const Input& a) noexcept {
 if(!a.source||!a.protocol||!a.sample||a.mass_g<1||a.mass_g>mass_max||
 !a.count||a.count>max_steps||!a.significant||a.significant>9||
 !bounded(a.origin_um,origin_max)||!bounded(a.velocity_mm_s,velocity_max))return false;
 U t=0;
 for(unsigned i=0;i<max_steps;++i){
  const auto& s=a.segment[i];
  if(i>=a.count){if(s.duration_ms||!zero(s.impulse))return false;continue;}
  if(!s.duration_ms||s.duration_ms>time_max-t||!bounded(s.impulse,impulse_max))return false;
  t+=s.duration_ms;
 }
 return true;
}
// Validated domains: momentum <=10^10 per axis; 2*K <=3*10^15;
// doubled work per impulse <=1.2*10^16, sum <=1.92*10^17.
// Position <=1.1*10^12 um by total duration and velocity bounds.
constexpr bool state(U t,Vec x,Vec v,I mass,State& out) noexcept {
 if(t>time_max||mass<1||mass>mass_max||!bounded(x,position_max)||!bounded(v,velocity_max))return false;
 State z{};z.elapsed_ms=t;z.position_um=x;z.velocity_mm_s=v;
 for(unsigned k=0;k<3;++k){z.momentum.x[k]=mass*v.x[k];z.twice_energy_nj+=mass*v.x[k]*v.x[k];}
 out=z;return true;
}
constexpr bool same(const State& a,const State& b) noexcept {
 return a.elapsed_ms==b.elapsed_ms&&equal(a.position_um,b.position_um)&&
 equal(a.velocity_mm_s,b.velocity_mm_s)&&equal(a.momentum,b.momentum)&&
 a.twice_energy_nj==b.twice_energy_nj;
}
// Independent reverse traversal: remove each impulse before undoing its coast.
// Checks every intermediate state, not just the endpoint. No rounding.
constexpr bool reverse_check(const Report& r) noexcept {
 const auto& a=r.input;
 if(!valid(a)||r.count!=a.count)return false;
 State cur{},initial{};
 if(!state(r.final.elapsed_ms,r.final.position_um,r.final.velocity_mm_s,a.mass_g,cur)||
 !same(cur,r.final)||!state(0,a.origin_um,a.velocity_mm_s,a.mass_g,initial)||!same(initial,r.initial))return false;
 for(unsigned i=a.count;i>0;--i){
  const auto& s=a.segment[i-1];const auto& w=r.step[i-1];
  if(!same(cur,w.after)||cur.elapsed_ms<s.duration_ms||
   w.input.duration_ms!=s.duration_ms||!equal(w.input.impulse,s.impulse))return false;
  Vec v{},x=cur.position_um;
  for(unsigned k=0;k<3;++k){
   const I old_p=cur.momentum.x[k]-s.impulse.x[k];
   if(old_p%a.mass_g)return false;
   v.x[k]=old_p/a.mass_g;
  }
  if(!bounded(v,velocity_max))return false;
  State coast{},before{};
  if(!state(cur.elapsed_ms,x,v,a.mass_g,coast)||!same(coast,w.coast_end))return false;
  for(unsigned k=0;k<3;++k)x.x[k]-=v.x[k]*static_cast<I>(s.duration_ms);
  if(!state(cur.elapsed_ms-s.duration_ms,x,v,a.mass_g,before)||!same(before,w.before))return false;
  I work=0;
  for(unsigned k=0;k<3;++k)work+=s.impulse.x[k]*(cur.velocity_mm_s.x[k]+v.x[k]);
  if(work!=w.twice_work_nj||cur.twice_energy_nj-before.twice_energy_nj!=work)return false;
  cur=before;
 }
 return same(cur,initial);
}
// R06 admits exact integer velocities only. A nonintegral impulse/mass
// or a resulting velocity outside the admitted lattice yields HOLD,
// never a rounded velocity or partial accepted output.
constexpr Status evaluate(const Input& a,Report& out) noexcept {
 if(!valid(a))return Status::REJECTED;
 Report z{};z.input=a;
 if(!state(0,a.origin_um,a.velocity_mm_s,a.mass_g,z.initial))return Status::REJECTED;
 State cur=z.initial;z.peak_twice_energy_nj=static_cast<U>(cur.twice_energy_nj);
 for(unsigned i=0;i<a.count;++i){
  const auto& s=a.segment[i];Witness w{};w.input=s;w.before=cur;
  Vec x=cur.position_um,v{};
  for(unsigned k=0;k<3;++k){
   x.x[k]+=cur.velocity_mm_s.x[k]*static_cast<I>(s.duration_ms);
   if(s.impulse.x[k]%a.mass_g)return Status::HOLD;
   v.x[k]=cur.velocity_mm_s.x[k]+s.impulse.x[k]/a.mass_g;
  }
  const U t=cur.elapsed_ms+s.duration_ms;
  if(!state(t,x,cur.velocity_mm_s,a.mass_g,w.coast_end)||!state(t,x,v,a.mass_g,w.after))return Status::HOLD;
  if(!equal(w.before.momentum,w.coast_end.momentum)||
   w.before.twice_energy_nj!=w.coast_end.twice_energy_nj)return Status::HOLD;
  for(unsigned k=0;k<3;++k){
   const I j=s.impulse.x[k];
   if(w.after.momentum.x[k]-w.before.momentum.x[k]!=j)return Status::HOLD;
   w.twice_work_nj+=j*(v.x[k]+cur.velocity_mm_s.x[k]);
   z.net_impulse.x[k]+=j;z.gross_impulse_l1+=abs_component(j);
  }
  if(w.after.twice_energy_nj-w.before.twice_energy_nj!=w.twice_work_nj)return Status::HOLD;
  z.net_twice_work_nj+=w.twice_work_nj;
  z.elapsed_coast_ms+=s.duration_ms;
  if(zero(s.impulse))++z.zero_impulse_boundaries;
  const U e=static_cast<U>(w.after.twice_energy_nj);
  if(e>z.peak_twice_energy_nj)z.peak_twice_energy_nj=e;
  z.step[z.count++]=w;cur=w.after;
 }
 z.final=cur;
 for(unsigned k=0;k<3;++k){
  z.displacement_um.x[k]=cur.position_um.x[k]-z.initial.position_um.x[k];
  if(cur.momentum.x[k]-z.initial.momentum.x[k]!=z.net_impulse.x[k])return Status::HOLD;
 }
 if(cur.elapsed_ms!=z.elapsed_coast_ms||
 cur.twice_energy_nj-z.initial.twice_energy_nj!=z.net_twice_work_nj||!reverse_check(z))return Status::HOLD;
 if(P::decimal({static_cast<U>(z.initial.twice_energy_nj),2},a.significant,z.initial_energy)!=Status::PASS||
 P::decimal({static_cast<U>(z.final.twice_energy_nj),2},a.significant,z.final_energy)!=Status::PASS||
 P::decimal({z.peak_twice_energy_nj,2},a.significant,z.peak_energy)!=Status::PASS)return Status::HOLD;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
