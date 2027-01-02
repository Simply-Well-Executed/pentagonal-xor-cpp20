/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R05.hpp"
#include "BIOFIZZ_FLEC_R06_EM.hpp"
#include "BIOFIZZ_FLEC_R06_ACOUSTICS.hpp"
#include "BIOFIZZ_FLEC_R06_BOUNDARY.hpp"
// Additive R06 sidecar. R05 baseline and FLC4 v1 remain unchanged.
namespace GLONASS::BIOFIZZ::FLEC_R06::INTEGRATION {
namespace A=FLEC_R05;namespace F=FLEC_R04;namespace T=FLEC_R03;
using A::MODE;
inline constexpr unsigned CAP=4;
enum class KIND:unsigned {VACUUM_EM,LOSSLESS_EM,ACOUSTIC};
struct SEGMENT {U id{},length_mm{};KIND kind{};EM::MATERIAL em{};ACOUSTICS::MATERIAL acoustic{};};
struct PATH {U id{},plan_id{};A::EPOCH epoch{};A::SOURCE_ID source{};A::ROUTE_ID route{};
 A::WAVELENGTH_ID wavelength{};U frequency_hz{};unsigned count{};SEGMENT segment[CAP]{};};
struct SEGMENT_WITNESS {U id{},length_mm{},material_id{},material_revision{};KIND kind{};
 INTERVAL speed_m_s{},impedance{},delay_seconds{};bool impedance_known{};};
enum class WINDOW:unsigned {INSIDE,OUTSIDE,AMBIGUOUS};
struct PREDICTION {U path_id{},plan_id{};A::EPOCH epoch{};A::SOURCE_ID source{};A::ROUTE_ID route{};
 A::WAVELENGTH_ID wavelength{};U frequency_hz{};unsigned count{},unknown_boundary{};
 SEGMENT_WITNESS segment[CAP]{};INTERVAL delay_seconds{},arrival_samples{},single_pass_power{};
 T::TIME arrival_lo{},arrival_hi{};A::STATION_ID receiver{};A::CLOCK_ID clock{};WINDOW window{};};
constexpr bool empty(EM::MATERIAL m) noexcept {return !m.id&&!m.revision&&!m.epsilon_pf_m&&!m.mu_nh_m&&!m.sigma_ns_m;}
constexpr bool empty(ACOUSTICS::MATERIAL m) noexcept {return !m.id&&!m.revision&&!m.density_g_m3&&!m.bulk_pa&&!unsigned(m.medium);}
constexpr bool segment(SEGMENT s,U hz,A::MEDIUM family,SEGMENT_WITNESS& out) noexcept {
 if(!s.id||!s.length_mm||s.length_mm>A::MAX_LENGTH_MM||!hz)return false;
 SEGMENT_WITNESS t{};t.id=s.id;t.length_mm=s.length_mm;t.kind=s.kind;
 if(family==A::MEDIUM::VACUUM_EM&&s.kind==KIND::VACUUM_EM){
  INTERVAL wavelength{};if(!empty(s.em)||!empty(s.acoustic)||!EM::vacuum(hz,t.speed_m_s,wavelength))return false;
 }else if(family==A::MEDIUM::VACUUM_EM&&s.kind==KIND::LOSSLESS_EM){
  EM::LOSSLESS e{};if(!empty(s.acoustic)||!EM::lossless(s.em,hz,e))return false;
  t.material_id=s.em.id;t.material_revision=s.em.revision;t.speed_m_s=e.velocity_m_s;t.impedance=e.impedance_ohm;t.impedance_known=true;
 }else if(family==A::MEDIUM::AIR_ACOUSTIC&&s.kind==KIND::ACOUSTIC){
  ACOUSTICS::WAVE w{};if(!empty(s.em)||!ACOUSTICS::analyze(s.acoustic,hz,{0,1},w))return false;
  t.material_id=s.acoustic.id;t.material_revision=s.acoustic.revision;t.speed_m_s=w.velocity_m_s;t.impedance=w.impedance_pa_s_m;t.impedance_known=true;
 }else return false;
 Q length{};if(!make(s.length_mm,1000,length)||!div(length,t.speed_m_s.hi,t.delay_seconds.lo)||
 !div(length,t.speed_m_s.lo,t.delay_seconds.hi))return false;
 out=t;return true;
}
constexpr bool predict(MODE mode,const A::GRAPH& g,const A::PLAN& plan,const PATH& path,PREDICTION& out) noexcept {
 if(unsigned(mode)>1||!A::valid(g)||!path.id||!plan.id||path.plan_id!=plan.id||
 !A::same(path.epoch,g.epoch)||!path.count||path.count>CAP||!path.source.v||
 path.source.v!=plan.source.v||path.source.v!=plan.profile.A.source||path.route.v!=plan.route.v||
 path.route.v!=plan.profile.A.route||plan.profile.rate!=g.epoch.rate||!A::B::valid(plan.raw))return false;
 F::COEFF c{};unsigned ri=0,rx=0;
 if(!F::coeff(plan.profile,c)||!A::route_index(g,path.route,ri))return false;
 const A::ROUTE r=g.route[ri];
 if(path.wavelength.v!=r.wavelength.v||!A::station_index(g,r.to,rx)||
 plan.profile.first_sample+F::N>plan.launch||plan.launch<r.open||plan.launch>=r.close)return false;
 // Bind to the R05 nominal wavelength coordinate, without reinterpreting it as a material wavelength.
 Q carrier{};if(!make(A::speed(r.medium)*1000000ULL,r.wavelength_nm,carrier)||
 !same(carrier,{path.frequency_hz,1}))return false;
 PREDICTION t{};t.path_id=path.id;t.plan_id=plan.id;t.epoch=g.epoch;t.source=path.source;t.route=path.route;
 t.wavelength=path.wavelength;t.frequency_hz=path.frequency_hz;t.count=path.count;t.receiver=r.to;t.clock=g.station[rx].clock;
 t.single_pass_power={{1,1},{1,1}};U length=0;
 for(unsigned i=0;i<CAP;++i){
  const SEGMENT s=path.segment[i];
  if(i>=path.count){if(s.id||s.length_mm||unsigned(s.kind)||!empty(s.em)||!empty(s.acoustic))return false;continue;}
  for(unsigned j=0;j<i;++j)if(s.id==path.segment[j].id)return false;
  if(!sum(length,s.length_mm,length)||!segment(s,path.frequency_hz,r.medium,t.segment[i]))return false;
 }
 if(length!=r.length_mm)return false;
 // Alternative accumulation orders; shared physical arithmetic, no threads.
 for(unsigned k=0;k<path.count;++k){
  const unsigned i=mode==MODE::GOLDEN?k:path.count-1-k;
  if(!add(t.delay_seconds.lo,t.segment[i].delay_seconds.lo,t.delay_seconds.lo)||
     !add(t.delay_seconds.hi,t.segment[i].delay_seconds.hi,t.delay_seconds.hi))return false;
 }
 for(unsigned i=1;i<path.count;++i){
  const auto& left=t.segment[i-1];const auto& right=t.segment[i];
  if(!left.impedance_known||!right.impedance_known||!same(left.impedance.lo,left.impedance.hi)||!same(right.impedance.lo,right.impedance.hi)){
   t.unknown_boundary|=1u<<(i-1);t.single_pass_power.lo={0,1};continue;
  }
  const auto family=r.medium==A::MEDIUM::VACUUM_EM?BOUNDARY::FAMILY::EM:BOUNDARY::FAMILY::ACOUSTIC;
  BOUNDARY::NORMAL b{};
  if(!BOUNDARY::normal({family,left.impedance.lo},{family,right.impedance.lo},b)||
     !scale(t.single_pass_power,b.transmission_power,t.single_pass_power))return false;
 }
 if(!scale(t.delay_seconds,{g.epoch.rate,1},t.arrival_samples)||
 !add(t.arrival_samples.lo,{plan.launch,1},t.arrival_samples.lo)||
 !add(t.arrival_samples.hi,{plan.launch,1},t.arrival_samples.hi)||
 !T::quantize(t.arrival_samples.lo.n,t.arrival_samples.lo.d,0,t.arrival_lo)||
 !T::quantize(t.arrival_samples.hi.n,t.arrival_samples.hi.d,0,t.arrival_hi))return false;
 t.window=(cmp(t.arrival_samples.lo,{r.close,1})>=0||t.arrival_lo.sample>=r.close)?WINDOW::OUTSIDE:
 (cmp(t.arrival_samples.hi,{r.close,1})>=0||t.arrival_hi.sample>=r.close)?WINDOW::AMBIGUOUS:WINDOW::INSIDE;
 out=t;return true;
}
constexpr bool same(const SEGMENT_WITNESS& a,const SEGMENT_WITNESS& b) noexcept {
 return a.id==b.id&&a.length_mm==b.length_mm&&a.material_id==b.material_id&&a.material_revision==b.material_revision&&
 a.kind==b.kind&&FLEC_R06::same(a.speed_m_s,b.speed_m_s)&&FLEC_R06::same(a.impedance,b.impedance)&&
 FLEC_R06::same(a.delay_seconds,b.delay_seconds)&&a.impedance_known==b.impedance_known;
}
constexpr bool same(const PREDICTION& a,const PREDICTION& b) noexcept {
 if(a.path_id!=b.path_id||a.plan_id!=b.plan_id||!A::same(a.epoch,b.epoch)||a.source.v!=b.source.v||a.route.v!=b.route.v||
 a.wavelength.v!=b.wavelength.v||a.frequency_hz!=b.frequency_hz||a.count!=b.count||a.count>CAP||
 a.unknown_boundary!=b.unknown_boundary||!FLEC_R06::same(a.delay_seconds,b.delay_seconds)||
 !FLEC_R06::same(a.arrival_samples,b.arrival_samples)||!FLEC_R06::same(a.single_pass_power,b.single_pass_power)||
 !T::same(a.arrival_lo,b.arrival_lo)||!T::same(a.arrival_hi,b.arrival_hi)||a.receiver.v!=b.receiver.v||a.clock.v!=b.clock.v||
 a.window!=b.window)return false;
 for(unsigned i=0;i<CAP;++i)if(!same(a.segment[i],b.segment[i]))return false;
 return true;
}
inline constexpr unsigned ARRIVAL_BIT=1,POWER_BIT=2,PACKET_BIT=4,ALL=7,IDENTITY_BIT=8;
struct OBSERVATION {U path_id{},plan_id{};A::EPOCH epoch{};A::SOURCE_ID source{};A::ROUTE_ID route{};
 A::STATION_ID receiver{};A::CLOCK_ID clock{};unsigned present{};U arrival_sample{};Q power_fraction{};F::PACKET packet{};};
struct ASSESSMENT {PREDICTION predicted{};unsigned missing{},contradicted{};bool model_hazard{};A::STATUS status{};};
constexpr bool compare(MODE m,const A::GRAPH& g,const A::PLAN& p,const PATH& path,const OBSERVATION& o,ASSESSMENT& out) noexcept {
 PREDICTION t{};
 if(!predict(m,g,p,path,t)||o.present>ALL)return false;
 unsigned bad=0;
 if(o.present&&(o.path_id!=path.id||o.plan_id!=p.id||!A::same(o.epoch,g.epoch)||o.source.v!=p.source.v||
 o.route.v!=p.route.v||o.receiver.v!=t.receiver.v||o.clock.v!=t.clock.v))bad|=IDENTITY_BIT;
 if((o.present&ARRIVAL_BIT)&&(o.arrival_sample<t.arrival_lo.sample||o.arrival_sample>t.arrival_hi.sample||t.window==WINDOW::OUTSIDE))bad|=ARRIVAL_BIT;
 if((o.present&POWER_BIT)&&(!FLEC_R06::valid(o.power_fraction)||cmp(o.power_fraction,t.single_pass_power.lo)<0||
 cmp(o.power_fraction,t.single_pass_power.hi)>0))bad|=POWER_BIT;
 if((o.present&PACKET_BIT)&&!F::pipi(p.profile,p.raw,o.packet))bad|=PACKET_BIT;
 const bool hazard=t.unknown_boundary||t.window!=WINDOW::INSIDE||t.arrival_lo.sample!=t.arrival_hi.sample;
 const unsigned missing=ALL^o.present;
 out={t,missing,bad,hazard,bad?A::STATUS::CONTRADICTED:missing||hazard?A::STATUS::HAZARD:A::STATUS::MATCH};return true;
}
constexpr bool same(const ASSESSMENT& a,const ASSESSMENT& b) noexcept {
 return same(a.predicted,b.predicted)&&a.missing==b.missing&&a.contradicted==b.contradicted&&
 a.model_hazard==b.model_hazard&&a.status==b.status;
}
constexpr bool pipi(const A::GRAPH& g,const A::PLAN& p,const PATH& path,const OBSERVATION& o,const ASSESSMENT& reported) noexcept {
 ASSESSMENT a{},b{};
 return compare(MODE::GOLDEN,g,p,path,o,a)&&compare(MODE::VAMPIRE,g,p,path,o,b)&&same(a,b)&&same(a,reported);
}
static_assert(sizeof(PATH)<4096&&sizeof(PREDICTION)<4096);
} // GLONASS::BIOFIZZ::FLEC_R06::INTEGRATION
