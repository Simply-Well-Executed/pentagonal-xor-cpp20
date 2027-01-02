/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R03.hpp"
namespace F=GLONASS::BIOFIZZ::FLEC_R03;
constexpr bool boundaries() noexcept {
 F::SOURCE s{};s.profile={{1,2,3,4,5},6,7,8,9,10,5,1,1};s.count=4;
 s.event[0]={1,F::KIND::NOTE_ON,0,60,1};
 s.event[1]={1,F::KIND::TEMPO,0,1500000,0};
 s.event[2]={2,F::KIND::NOTE_OFF,0,60,127};
 s.event[3]={3,F::KIND::PROGRAM,0,2,0};
 F::LEDGER t{};
 if(!F::analyze(F::MODE::VAMPIRE,s,t)||!F::pipi(s,t)||
 t.cell[0].time.sample!=6||t.cell[0].time.branch!=F::ROUND::TIE_UP_ODD||
 t.cell[1].time.sample!=6||t.cell[2].time.sample!=7||t.cell[3].time.sample!=8||
 t.cell[3].time.branch!=F::ROUND::TIE_DOWN_ODD)return false;
 auto bad=s;bad.event[2].tick=0;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.event[0].b=0;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.event[1].a=0;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.profile.first_sample=~F::U(0);
 if(F::analyze(F::MODE::VAMPIRE,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.profile.raw_id=bad.profile.A.source;
 if(F::analyze(F::MODE::VAMPIRE,bad,t)||!F::pipi(s,t))return false;
 bad=s;bad.event[4].tick=1;
 if(F::analyze(F::MODE::GOLDEN,bad,t)||!F::pipi(s,t))return false;
 auto z=t;z.profile.bank_revision++;
 if(F::pipi(s,z))return false;
 z=t;z.cell[2].tempo_before++;
 if(F::pipi(s,z))return false;
 z=t;z.cell[0].time.remainder++;
 if(F::pipi(s,z))return false;
 z=t;z.cell[4].time.sample++;
 if(F::pipi(s,z))return false;
 F::TIME x{};F::U tau=99;
 if(!F::quantize(1,3,0,x)||x.sample!=0||x.branch!=F::ROUND::DOWN||
 !F::quantize(2,3,0,x)||x.sample!=1||x.branch!=F::ROUND::UP||
 F::quantize(1,0,0,x)||x.sample!=1||
 F::tau_ps({0,100},tau)||tau!=99||!F::tau_ps({220000,100},tau)||tau!=22000000)return false;
 s.profile.first_sample=0;s.profile.rate=192000;s.event[0]={0,F::KIND::TEMPO,0,F::MAX_TEMPO,0};
 s.event[1]={F::MAX_TICK,F::KIND::NOTE_ON,15,127,127};s.event[2]={};s.event[3]={};s.count=2;
 return F::analyze(F::MODE::GOLDEN,s,t)&&F::pipi(s,t)&&
 t.cell[1].time.numerator==F::U(1000000)*16777215*192000&&t.cell[1].time.sample==3221225280000ULL;
}
static_assert(boundaries());
int main(){
 unsigned count=0;
 constexpr unsigned rates[]={1,44100,48000,192000}, ppqn[]={1,3,480,32767};
 for(unsigned rate:rates)for(unsigned ppq:ppqn)for(unsigned tempo=1;tempo<=4;++tempo){
  F::SOURCE s{};s.profile={{1,2,3,4,5},6,7,8,9,10,17,ppq,rate};s.count=4;
  s.event[0]={0,F::KIND::NOTE_ON,1,60,1};
  s.event[1]={ppq,F::KIND::TEMPO,0,tempo*250000,0};
  s.event[2]={ppq,F::KIND::CONTROL,1,7,127};
  s.event[3]={2*ppq,F::KIND::NOTE_OFF,1,60,0};
  F::LEDGER t{};if(!F::analyze(F::MODE::GOLDEN,s,t)||!F::pipi(s,t))return 1;
  if(t.cell[1].time.numerator!=F::U(ppq)*500000*rate||
     t.cell[3].time.numerator!=F::U(ppq)*(500000+tempo*250000)*rate)return 2;
  ++count;
 }
 return count==64&&boundaries()&&F::fixture()&&F::RELEASE_HOLD?0:3;
}
