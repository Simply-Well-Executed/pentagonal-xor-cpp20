/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R05.hpp"
namespace A=GLONASS::BIOFIZZ::FLEC_R05;
namespace F=A::F;
namespace T=A::T;
constexpr A::GRAPH graph() noexcept {
 A::GRAPH g{};g.epoch={1,1800000000,2,3,48000};g.stations=3;g.routes=2;
 g.station[0]={{11},{21},{0,0,0}};
 g.station[1]={{12},{22},{299792458,0,0}};
 g.station[2]={{13},{23},{0,343000,0}};
 g.route[0]={{101},{11},{12},{41},1550,299792458,0,100000,A::MEDIUM::VACUUM_EM};
 g.route[1]={{102},{11},{13},{42},343000000,343000,0,100000,A::MEDIUM::AIR_ACOUSTIC};
 return g;
}
constexpr A::PLAN plan(A::U id,A::U route,A::U launch) noexcept {
 A::PLAN p{};p.id=id;p.source={51};p.route={route};p.launch=launch;
 p.profile={{51,52,53,route,54},launch-4,{220000,100},48000,0,F::MIX::DIRECT};
 p.raw={{1000,-1000,32767,-32768}};return p;
}
// Analytic timing constants supplied separately from timing()/analyze().
// Payloads generated synthetically by R04, not independently acquired hardware.
constexpr bool observation(const A::PLAN& p,unsigned present,A::OBSERVATION& out) noexcept {
 const A::GRAPH g=graph();A::OBSERVATION o{};o.id=p.id;o.epoch=g.epoch;o.present=present;
 F::PACKET packet{};
 if(!F::encode(A::MODE::VAMPIRE,p.profile,p.raw,packet))return false;
 o.tx={{11},{21},p.source,p.route,p.launch,packet};
 if(p.route.v==101&&p.launch==100){
  o.flight={p.route,{41},p.source,A::MEDIUM::VACUUM_EM,{299792458,299792458000ULL},
   {44369283784000ULL,299792458000ULL,148,0,T::ROUND::EXACT}};
  o.rx={{12},{22},p.source,p.route,148,packet};
 }else if(p.route.v==102&&p.launch==200){
  o.flight={p.route,{42},p.source,A::MEDIUM::AIR_ACOUSTIC,{343000,343000},
   {16532600000ULL,343000,48200,0,T::ROUND::EXACT}};
  o.rx={{13},{23},p.source,p.route,48200,packet};
 }else return false;
 out=o;return true;
}
constexpr bool timing_cases() noexcept {
 auto g=graph();const auto p=plan(1,101,100);A::TIMING t{};
 if(!A::valid(g)||!A::timing(g,p,t)||t.arrival.sample!=148||
 !A::same(t.delay_seconds,{299792458,299792458000ULL})||
 !A::same(t.carrier_hz,{299792458000000000ULL,1550})||
 !A::timing(g,plan(2,102,200),t)||t.arrival.sample!=48200||
 !A::same(t.carrier_hz,{343000000000ULL,343000000}))return false;
 auto bad=g;bad.station[1].p.x++;
 if(A::valid(bad))return false;
 bad=g;bad.station[2].clock=bad.station[1].clock;
 if(A::valid(bad))return false;
 bad=g;bad.route[0].close=148;
 if(A::timing(bad,p,t)||t.arrival.sample!=48200)return false;
 bad=g;bad.route[0].wavelength=bad.route[1].wavelength;
 if(A::valid(bad))return false;
 bad=g;bad.station[1].p.x=1;bad.route[0].length_mm=1;
 if(!A::timing(bad,p,t)||t.arrival.sample!=100||t.arrival.remainder!=48000||t.arrival.branch!=T::ROUND::DOWN)return false;
 bad=g;bad.station[1].p={3,4,12};bad.route[0].length_mm=13;
 if(!A::valid(bad)||A::squared_distance({0,0,0},{3,4,12})!=169)return false;
 return A::squared_distance({A::MAX_COORD_MM+1,0,0},{0,0,0})==~A::U(0);
}
static_assert(timing_cases());
int main(){
 const auto g=graph();A::EXPECTED e{};e.count=3;
 e.plan[0]=plan(1,101,100);e.plan[1]=plan(2,102,200);e.plan[2]=plan(3,101,300);
 A::OBSERVED o{};o.count=2;
 unsigned cases=0;
 for(unsigned m=0;m<=A::ALL;++m)for(unsigned n=0;n<=A::ALL;++n){
  if(!observation(e.plan[0],m,o.record[0])||!observation(e.plan[1],n,o.record[1]))return 1;
  A::LEDGER a{},b{};
  if(!A::analyze(A::MODE::GOLDEN,g,e,o,a)||!A::analyze(A::MODE::VAMPIRE,g,e,o,b)||
     !A::same(a,b)||!A::pipi(g,e,o,a)||a.matched!=(unsigned(m==7)+unsigned(n==7))||
     a.hazard!=3-a.matched||a.contradicted||a.witness[0].missing!=(7^m)||
     a.witness[1].missing!=(7^n)||a.witness[2].missing!=7)return 2;
  ++cases;
 }
 A::LEDGER l{};
 auto bad=o;bad.record[0].rx.sample++;bad.record[0].present=A::RX_BIT;
 if(!A::analyze(A::MODE::VAMPIRE,g,e,bad,l)||l.witness[0].status!=A::STATUS::CONTRADICTED||
    l.witness[0].missing!=3||l.witness[0].contradicted!=A::RX_BIT)return 3;
 bad=o;bad.record[0].tx.packet.bytes[0]^=1;
 if(!A::analyze(A::MODE::GOLDEN,g,e,bad,l)||l.witness[0].contradicted!=5)return 4;
 bad=o;bad.record[1].epoch.revision++;
 if(!A::analyze(A::MODE::VAMPIRE,g,e,bad,l)||l.witness[1].contradicted!=8)return 5;
 bad=o;bad.record[0].flight.medium=A::MEDIUM::AIR_ACOUSTIC;
 if(!A::analyze(A::MODE::GOLDEN,g,e,bad,l)||l.witness[0].contradicted!=2)return 6;
 const auto saved=l;bad=o;bad.record[1].id=1;
 if(A::analyze(A::MODE::GOLDEN,g,e,bad,l)||!A::same(l,saved))return 7;
 bad=o;bad.record[1].id=4;
 if(A::analyze(A::MODE::GOLDEN,g,e,bad,l)||!A::same(l,saved))return 8;
 bad=o;bad.record[0].present=8;
 if(A::analyze(A::MODE::GOLDEN,g,e,bad,l)||!A::same(l,saved))return 9;
 if(!A::analyze(A::MODE::GOLDEN,g,e,o,l))return 10;
 l.witness[2].missing=0;if(A::pipi(g,e,o,l))return 11;
 return cases==64&&timing_cases()&&A::RELEASE_HOLD?0:12;
}
