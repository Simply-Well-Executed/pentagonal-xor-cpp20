/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_ORACLE.hpp"
namespace O=GLONASS::BIOFIZZ::FLEC_R07::ORACLE;
namespace I=O::I;namespace A=O::A;namespace H=O::H;
constexpr bool boundary() noexcept {
 A::GRAPH g{};g.epoch={1,1800000000,2,3,48000};g.stations=2;g.routes=1;
 g.station[0]={{11},{21},{0,0,0}};g.station[1]={{12},{22},{686000,0,0}};
 g.route[0]={{101},{11},{12},{41},343000000,686000,0,100000,A::MEDIUM::AIR_ACOUSTIC};
 A::PLAN p{};p.id=1;p.source={51};p.route={101};p.launch=100;
 p.profile={{51,52,53,101,54},96,{220000,100},48000,0,I::F::MIX::DIRECT};
 I::PATH path{};path.id=61;path.plan_id=1;path.epoch=g.epoch;path.source={51};path.route={101};
 path.wavelength={41};path.frequency_hz=1000;path.count=2;
 path.segment[0]={71,343000,I::KIND::ACOUSTIC,{}, {81,1,1000,117649,H::ACOUSTICS::MEDIUM::AIR}};
 path.segment[1]=path.segment[0];path.segment[1].id=72;
 I::OBSERVATION o{};o.present=I::ARRIVAL_BIT;o.arrival_sample=96100;O::REVIEW w{};
 if(!O::preflight(g,p,path,o,w)||w.flags||!w.predicted||w.model.arrival_lo.sample!=96100)return false;
 o.arrival_sample=100000;
 if(!O::preflight(g,p,path,o,w)||w.flags!=O::ARRIVAL_OUTSIDE)return false;
 path.segment[1].acoustic.bulk_pa++;
 if(!O::preflight(g,p,path,o,w)||!(w.flags&O::MATERIAL_CONFLICT))return false;
 path.frequency_hz++;
 if(!O::preflight(g,p,path,o,w)||!(w.flags&O::UNSUPPORTED_CARRIER)||w.predicted)return false;
 // Optical carrier outside the frozen P1/P5 profile, even when caller labels it incorrectly.
 g.station[1].p={1000,0,0};g.route[0].length_mm=1000;g.route[0].medium=A::MEDIUM::VACUUM_EM;g.route[0].wavelength_nm=1550;
 return O::preflight(g,p,path,o,w)&&(w.flags&O::UNSUPPORTED_CARRIER)&&!w.predicted;
}
static_assert(boundary());
int main(){
 unsigned pairs=0,roots=0;
 for(O::U a=0;a<8;++a)for(O::U b=1;b<=8;++b)
 for(O::U c=0;c<8;++c)for(O::U d=1;d<=8;++d){
  if(!O::rational_case({a,b},{c,d}))return 1;++pairs;
 }
 for(unsigned n=0;n<256;++n){if(!O::root_case(n))return 2;++roots;}
 return pairs==4096&&roots==256&&boundary()&&O::physical_oracles()&&O::RELEASE_HOLD?0:3;
}
