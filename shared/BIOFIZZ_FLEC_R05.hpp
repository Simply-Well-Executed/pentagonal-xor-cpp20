/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R04.hpp"
// AIRMAN x CRWARSTARS: synthetic snapshot geometry, scheduled directed links.
// No orbit, hardware, physical link availability, authentication or live clock claim.
namespace GLONASS::BIOFIZZ::FLEC_R05 {
namespace B=FLEC_R01;namespace F=FLEC_R04;namespace T=FLEC_R03;
using B::U;using B::L;using B::MODE;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
inline constexpr unsigned STATIONS=9,ROUTES=16,CAP=8;
inline constexpr U MAX_SAMPLE=1000000,MAX_LENGTH_MM=4000000000ULL;
inline constexpr L MAX_COORD_MM=1000000000LL;
inline constexpr U LIGHT_MM_S=299792458000ULL,AIR_MM_S=343000;
static_assert(3ULL*2000000000ULL*2000000000ULL<~U(0));
static_assert(MAX_SAMPLE*LIGHT_MM_S+MAX_LENGTH_MM*FLEC_R02::MAX_RATE<(U(1)<<62));
struct STATION_ID {U v{};};
struct SOURCE_ID {U v{};};
struct ROUTE_ID {U v{};};
struct WAVELENGTH_ID {U v{};};
struct CLOCK_ID {U v{};};
struct EPOCH {U id{},unix_second{},frame_id{},revision{};unsigned rate{};};
struct POINT {L x{},y{},z{};}; // Cartesian millimetres, fixed snapshot, not orbital elements.
struct STATION {STATION_ID id{};CLOCK_ID clock{};POINT p{};};
enum class MEDIUM:unsigned {VACUUM_EM,AIR_ACOUSTIC};
struct ROUTE {ROUTE_ID id{};STATION_ID from{},to{};WAVELENGTH_ID wavelength{};U wavelength_nm{},length_mm{},open{},close{};MEDIUM medium{};};
struct GRAPH {EPOCH epoch{};unsigned stations{},routes{};STATION station[STATIONS]{};ROUTE route[ROUTES]{};};
struct RATIO {U n{},d{};};
constexpr bool same(RATIO a,RATIO b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(EPOCH a,EPOCH b) noexcept {
 return a.id==b.id&&a.unix_second==b.unix_second&&a.frame_id==b.frame_id&&a.revision==b.revision&&a.rate==b.rate;
}
constexpr bool valid(POINT p) noexcept {
 return p.x>=-MAX_COORD_MM&&p.x<=MAX_COORD_MM&&p.y>=-MAX_COORD_MM&&p.y<=MAX_COORD_MM&&p.z>=-MAX_COORD_MM&&p.z<=MAX_COORD_MM;
}
constexpr U squared_distance(POINT a,POINT b) noexcept {
 // Reject invalid points before signed subtraction; sentinel exceeds any valid square.
 if(!valid(a)||!valid(b))return ~U(0);
 // Each component difference <=2e9.
 const L x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
 return U(x*x)+U(y*y)+U(z*z);
}
constexpr U speed(MEDIUM m) noexcept {
 return m==MEDIUM::VACUUM_EM?LIGHT_MM_S:m==MEDIUM::AIR_ACOUSTIC?AIR_MM_S:0;
}
constexpr bool station_index(const GRAPH& g,STATION_ID id,unsigned& out) noexcept {
 if(g.stations>STATIONS||!id.v)return false;
 for(unsigned i=0;i<g.stations;++i)if(g.station[i].id.v==id.v){out=i;return true;}
 return false;
}
constexpr bool route_index(const GRAPH& g,ROUTE_ID id,unsigned& out) noexcept {
 if(g.routes>ROUTES||!id.v)return false;
 for(unsigned i=0;i<g.routes;++i)if(g.route[i].id.v==id.v){out=i;return true;}
 return false;
}
constexpr bool valid(const GRAPH& g) noexcept {
 const EPOCH e=g.epoch;
 if(!e.id||!e.frame_id||!e.revision||e.unix_second>4000000000ULL||
 !e.rate||e.rate>FLEC_R02::MAX_RATE||g.stations<2||g.stations>STATIONS||!g.routes||g.routes>ROUTES)return false;
 for(unsigned i=0;i<STATIONS;++i){
  const STATION s=g.station[i];
  if(i>=g.stations){if(s.id.v||s.clock.v||s.p.x||s.p.y||s.p.z)return false;continue;}
  if(!s.id.v||!s.clock.v||!valid(s.p))return false;
  for(unsigned j=0;j<i;++j)if(s.id.v==g.station[j].id.v||s.clock.v==g.station[j].clock.v)return false;
 }
 for(unsigned i=0;i<ROUTES;++i){
  const ROUTE r=g.route[i];
  if(i>=g.routes){
   if(r.id.v||r.from.v||r.to.v||r.wavelength.v||r.wavelength_nm||r.length_mm||r.open||r.close||unsigned(r.medium))return false;
   continue;
  }
  unsigned from=0,to=0;
  if(!r.id.v||!r.wavelength.v||!r.wavelength_nm||r.wavelength_nm>1000000000000ULL||
     !speed(r.medium)||!r.length_mm||r.length_mm>MAX_LENGTH_MM||r.open>=r.close||r.close>MAX_SAMPLE||
     !station_index(g,r.from,from)||!station_index(g,r.to,to)||from==to||
     squared_distance(g.station[from].p,g.station[to].p)!=r.length_mm*r.length_mm)return false;
  for(unsigned j=0;j<i;++j){
   const ROUTE q=g.route[j];
   if(q.id.v==r.id.v)return false;
   if(q.wavelength.v==r.wavelength.v&&(q.wavelength_nm!=r.wavelength_nm||q.medium!=r.medium))return false;
  }
 }
 return true;
}
// A packet is a logical message launched after its four source samples are held.
// Source sample index and launch timestamp are distinct. No bit-rate model.
struct PLAN {U id{};SOURCE_ID source{};ROUTE_ID route{};U launch{};F::PROFILE profile{};B::FRAME raw{};};
struct TIMING {RATIO delay_seconds{},carrier_hz{};T::TIME arrival{};CLOCK_ID tx_clock{},rx_clock{};};
constexpr bool timing(const GRAPH& g,const PLAN& p,TIMING& out) noexcept {
 if(!valid(g)||!p.id||!p.source.v||p.source.v!=p.profile.A.source||
 p.route.v!=p.profile.A.route||p.profile.rate!=g.epoch.rate||!B::valid(p.raw))return false;
 F::COEFF c{};unsigned ri=0,from=0,to=0;
 if(!F::coeff(p.profile,c)||!route_index(g,p.route,ri))return false;
 const ROUTE r=g.route[ri];const U v=speed(r.medium);
 if(p.profile.first_sample+F::N>p.launch||p.launch<r.open||p.launch>=r.close||
 !station_index(g,r.from,from)||!station_index(g,r.to,to))return false;
 const U n=p.launch*v+r.length_mm*g.epoch.rate;
 T::TIME t{};
 if(n>=r.close*v||!T::quantize(n,v,0,t)||t.sample>=r.close)return false;
 out={{r.length_mm,v},{v*1000000ULL,r.wavelength_nm},t,g.station[from].clock,g.station[to].clock};return true;
}
// Separate stage records: presence mask, not absence inferred from zero value.
// EPOCH is explicit on each bundle. Route and source are bound at each stage.
struct TX {STATION_ID station{};CLOCK_ID clock{};SOURCE_ID source{};ROUTE_ID route{};U sample{};F::PACKET packet{};};
struct FLIGHT {ROUTE_ID route{};WAVELENGTH_ID wavelength{};SOURCE_ID source{};MEDIUM medium{};RATIO delay_seconds{};T::TIME arrival{};};
struct RX {STATION_ID station{};CLOCK_ID clock{};SOURCE_ID source{};ROUTE_ID route{};U sample{};F::PACKET packet{};};
inline constexpr unsigned TX_BIT=1,FLIGHT_BIT=2,RX_BIT=4,ALL=7;
struct OBSERVATION {U id{};EPOCH epoch{};unsigned present{};TX tx{};FLIGHT flight{};RX rx{};};
enum class STATUS:unsigned {HAZARD,CONTRADICTED,MATCH};
struct WITNESS {U id{};unsigned missing{},contradicted{};STATUS status{};TIMING predicted{};};
constexpr bool same(TIMING a,TIMING b) noexcept {
 return same(a.delay_seconds,b.delay_seconds)&&same(a.carrier_hz,b.carrier_hz)&&T::same(a.arrival,b.arrival)&&
 a.tx_clock.v==b.tx_clock.v&&a.rx_clock.v==b.rx_clock.v;
}
constexpr bool same(WITNESS a,WITNESS b) noexcept {
 return a.id==b.id&&a.missing==b.missing&&a.contradicted==b.contradicted&&a.status==b.status&&same(a.predicted,b.predicted);
}
constexpr bool compare(const GRAPH& g,const PLAN& p,const OBSERVATION& o,WITNESS& out) noexcept {
 TIMING t{};unsigned ri=0;
 if(!timing(g,p,t)||!route_index(g,p.route,ri)||o.id!=p.id||o.present>ALL)return false;
 const ROUTE r=g.route[ri];
 unsigned bad=0;
 if(!same(o.epoch,g.epoch))bad|=8u; // epoch contradiction independent of missing stages
 if(o.present&TX_BIT){
  const TX& x=o.tx;
  if(x.station.v!=r.from.v||x.clock.v!=t.tx_clock.v||x.source.v!=p.source.v||x.route.v!=p.route.v||
     x.sample!=p.launch||!F::pipi(p.profile,p.raw,x.packet))bad|=TX_BIT;
 }
 if(o.present&FLIGHT_BIT){
  const FLIGHT& x=o.flight;
  if(x.route.v!=p.route.v||x.wavelength.v!=r.wavelength.v||x.source.v!=p.source.v||x.medium!=r.medium||
     !same(x.delay_seconds,t.delay_seconds)||!T::same(x.arrival,t.arrival))bad|=FLIGHT_BIT;
 }
 if(o.present&RX_BIT){
  const RX& x=o.rx;
  if(x.station.v!=r.to.v||x.clock.v!=t.rx_clock.v||x.source.v!=p.source.v||x.route.v!=p.route.v||
     x.sample!=t.arrival.sample||!F::pipi(p.profile,p.raw,x.packet))bad|=RX_BIT;
 }
 if((o.present&(TX_BIT|RX_BIT))==(TX_BIT|RX_BIT)&&!F::same(o.tx.packet,o.rx.packet))bad|=TX_BIT|RX_BIT;
 const unsigned missing=ALL^o.present;
 out={p.id,missing,bad,bad?STATUS::CONTRADICTED:missing?STATUS::HAZARD:STATUS::MATCH,t};return true;
}
struct EXPECTED {unsigned count{};PLAN plan[CAP]{};};
struct OBSERVED {unsigned count{};OBSERVATION record[CAP]{};};
struct LEDGER {unsigned count{};WITNESS witness[CAP]{};unsigned matched{},hazard{},contradicted{};};
constexpr bool analyze(MODE m,const GRAPH& g,const EXPECTED& e,const OBSERVED& o,LEDGER& out) noexcept {
 if(unsigned(m)>1||!valid(g)||!e.count||e.count>CAP||o.count>e.count)return false;
 for(unsigned i=0;i<e.count;++i)if(!e.plan[i].id||(i&&e.plan[i].id<=e.plan[i-1].id))return false;
 // Observed records ordered by ID; no duplicate or unexpected record.
 for(unsigned i=0;i<o.count;++i){
  if(!o.record[i].id||(i&&o.record[i].id<=o.record[i-1].id))return false;
  bool found=false;for(unsigned j=0;j<e.count;++j)if(o.record[i].id==e.plan[j].id)found=true;
  if(!found)return false;
 }
 LEDGER t{};t.count=e.count;unsigned cursor=0;
 for(unsigned i=0;i<e.count;++i){
  const PLAN& p=e.plan[i];
  OBSERVATION absent{};absent.id=p.id;absent.epoch=g.epoch;
  const OBSERVATION* record=&absent;
  if(m==MODE::GOLDEN){
   // Independent ID lookup per expected observation; parallel-eligible.
   for(unsigned j=0;j<o.count;++j)if(o.record[j].id==p.id)record=&o.record[j];
  }else if(cursor<o.count&&o.record[cursor].id==p.id){record=&o.record[cursor];++cursor;}
  if(!compare(g,p,*record,t.witness[i]))return false;
  switch(t.witness[i].status){
   case STATUS::MATCH:++t.matched;break;
   case STATUS::HAZARD:++t.hazard;break;
   case STATUS::CONTRADICTED:++t.contradicted;break;
  }
 }
 out=t;return true;
}
constexpr bool same(const LEDGER& a,const LEDGER& b) noexcept {
 if(a.count!=b.count||a.count>CAP||a.matched!=b.matched||a.hazard!=b.hazard||a.contradicted!=b.contradicted)return false;
 for(unsigned i=0;i<CAP;++i)if(!same(a.witness[i],b.witness[i]))return false;
 return true;
}
constexpr bool pipi(const GRAPH& g,const EXPECTED& e,const OBSERVED& o,const LEDGER& reported) noexcept {
 LEDGER a{},b{};return analyze(MODE::GOLDEN,g,e,o,a)&&analyze(MODE::VAMPIRE,g,e,o,b)&&same(a,b)&&same(a,reported);
}
static_assert(sizeof(GRAPH)<4096&&sizeof(EXPECTED)<4096&&sizeof(OBSERVED)<8192&&sizeof(LEDGER)<4096);
} // GLONASS::BIOFIZZ::FLEC_R05
