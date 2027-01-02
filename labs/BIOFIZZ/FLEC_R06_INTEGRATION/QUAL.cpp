/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R06_INTEGRATION.hpp"
namespace H=GLONASS::BIOFIZZ::FLEC_R06;
namespace I=H::INTEGRATION;namespace A=I::A;namespace F=I::F;
constexpr A::GRAPH graph(bool em) noexcept {
 A::GRAPH g{};g.epoch={1,1800000000,2,3,48000};g.stations=2;g.routes=1;
 g.station[0]={{11},{21},{0,0,0}};
 const H::U length=em?299792458:1843000;
 g.station[1]={{12},{22},{A::L(length),0,0}};
 g.route[0]={{101},{11},{12},{41},em?1000000000ULL:343000000ULL,length,0,1000000,
 em?A::MEDIUM::VACUUM_EM:A::MEDIUM::AIR_ACOUSTIC};
 return g;
}
constexpr A::PLAN plan() noexcept {
 A::PLAN p{};p.id=1;p.source={51};p.route={101};p.launch=100;
 p.profile={{51,52,53,101,54},96,{220000,100},48000,0,F::MIX::DIRECT};
 p.raw={{1000,-1000,32767,-32768}};return p;
}
constexpr I::PATH path(bool em) noexcept {
 I::PATH p{};p.id=61;p.plan_id=1;p.epoch=graph(em).epoch;p.source={51};p.route={101};p.wavelength={41};
 p.frequency_hz=em?299792458:1000;p.count=em?1:2;
 if(em)p.segment[0]={71,299792458,I::KIND::VACUUM_EM,{},{}};
 else {
  p.segment[0]={71,343000,I::KIND::ACOUSTIC,{}, {81,1,1000,117649,H::ACOUSTICS::MEDIUM::AIR}};
  p.segment[1]={72,1500000,I::KIND::ACOUSTIC,{}, {82,1,1000000,2250000000ULL,H::ACOUSTICS::MEDIUM::WATER}};
 }
 return p;
}
constexpr bool analytical() noexcept {
 const auto p=plan();I::PREDICTION t{};H::Q power{};
 if(!H::make(4ULL*343*1500000,1500343ULL*1500343,power)||
 !I::predict(A::MODE::GOLDEN,graph(false),p,path(false),t)||
 !H::same(t.delay_seconds,{{2,1},{2,1}})||t.arrival_lo.sample!=96100||t.arrival_hi.sample!=96100||
 !H::same(t.single_pass_power,{power,power})||t.unknown_boundary||t.window!=I::WINDOW::INSIDE)return false;
 auto bad=path(false);bad.segment[1].id=71;
 if(I::predict(A::MODE::GOLDEN,graph(false),p,bad,t)||t.arrival_lo.sample!=96100)return false;
 bad=path(false);bad.segment[1].length_mm++;
 if(I::predict(A::MODE::GOLDEN,graph(false),p,bad,t))return false;
 bad=path(false);bad.frequency_hz++;
 if(I::predict(A::MODE::GOLDEN,graph(false),p,bad,t))return false;
 bad=path(false);bad.segment[1].kind=I::KIND::VACUUM_EM;
 if(I::predict(A::MODE::GOLDEN,graph(false),p,bad,t))return false;
 auto g=graph(false);g.route[0].close=96100;
 if(!I::predict(A::MODE::VAMPIRE,g,p,path(false),t)||t.window!=I::WINDOW::OUTSIDE)return false;
 if(!I::predict(A::MODE::VAMPIRE,graph(true),p,path(true),t)||t.arrival_lo.sample!=148||
 !H::same(t.delay_seconds,{{1,1000},{1,1000}})||!H::same(t.single_pass_power,{{1,1},{1,1}}))return false;
 auto mix=path(true);mix.count=2;mix.segment[0].length_mm=100000000;
 mix.segment[1]={72,199792458,I::KIND::LOSSLESS_EM,{83,1,1000,100,0},{}};
 return I::predict(A::MODE::GOLDEN,graph(true),p,mix,t)&&t.unknown_boundary==1&&
 H::same(t.single_pass_power,{{0,1},{1,1}});
}
static_assert(analytical());
int main(){
 const auto g=graph(false);const auto p=plan();const auto route=path(false);I::OBSERVATION o{};
 o.path_id=61;o.plan_id=1;o.epoch=g.epoch;o.source={51};o.route={101};o.receiver={12};o.clock={22};
 o.arrival_sample=96100;
 if(!H::make(4ULL*343*1500000,1500343ULL*1500343,o.power_fraction)||
 !F::encode(A::MODE::VAMPIRE,p.profile,p.raw,o.packet))return 1;
 unsigned cases=0;I::ASSESSMENT w{};
 for(unsigned mask=0;mask<=I::ALL;++mask){
  o.present=mask;
  if(!I::compare(A::MODE::GOLDEN,g,p,route,o,w)||!I::pipi(g,p,route,o,w)||
     w.missing!=(I::ALL^mask)||w.contradicted||w.model_hazard||
     w.status!=(mask==I::ALL?A::STATUS::MATCH:A::STATUS::HAZARD))return 2;
  ++cases;
 }
 auto bad=o;bad.present=I::ARRIVAL_BIT;bad.arrival_sample++;
 if(!I::compare(A::MODE::GOLDEN,g,p,route,bad,w)||w.status!=A::STATUS::CONTRADICTED||
 w.missing!=6||w.contradicted!=I::ARRIVAL_BIT)return 3;
 bad=o;bad.packet.bytes[0]^=1;
 if(!I::compare(A::MODE::VAMPIRE,g,p,route,bad,w)||w.contradicted!=I::PACKET_BIT)return 4;
 bad=o;bad.power_fraction={1,1};bad.clock.v++;
 if(!I::compare(A::MODE::GOLDEN,g,p,route,bad,w)||w.contradicted!=(I::POWER_BIT|I::IDENTITY_BIT))return 5;
 const auto saved=w;bad=o;bad.present=8;
 if(I::compare(A::MODE::GOLDEN,g,p,route,bad,w)||!I::same(w,saved))return 6;
 return cases==8&&analytical()&&H::RELEASE_HOLD?0:7;
}
