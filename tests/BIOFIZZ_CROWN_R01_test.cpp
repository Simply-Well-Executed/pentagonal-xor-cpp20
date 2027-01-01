/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
#include "../shared/BIOFIZZ/BIOFIZZ_CROWN_R01.hpp"
#include "../shared/BIOFIZZ_CROWN_C7_R01.h"
namespace B=GLONASS::BIOFIZZ::CROWN_R01;
constexpr B::L expected[2][16]={
 {163840000,245760000,286720000,307200000,317440000,322560000,325120000,326400000,327040000,327360000,327520000,327600000,327640000,327660000,327670000,327675000},
 {163840000,245760000,122880000,225280000,112640000,220160000,110080000,218880000,109440000,218560000,109280000,218480000,109240000,218460000,109230000,218455000}
};
constexpr bool regression() {
 for(unsigned m=0;m<2;++m){
  B::STATE x{};B::SAMPLE s{};
  for(unsigned k=0;k<16;++k){
   if(!B::step(static_cast<B::MODE>(m),x,{25000,20000},s)||
     !B::balance(x,s)||s.next.v!=expected[m][k])return false;
   x=s.next;
  }
  if(B::step(static_cast<B::MODE>(m),x,{25000,20000},s)||s.next.v!=x.v)return false;
 }
 B::SAMPLE s{};s.energy=77;
 if(B::step(B::MODE::PASSIVE,{0,1,false},{25000,20000},s)||
 B::step(B::MODE::PASSIVE,{0,0,false},{20000,25000},s)||
 B::step(static_cast<B::MODE>(2),{0,0,false},{25000,20000},s)||s.energy!=77)return false;
 for(unsigned i=0;i<2;++i){
  if(!B::step(B::MODE::CONTROLLED,{15,B::LOW,bool(i)},{25000,20000},s)||!s.next.drive)return false;
  if(!B::step(B::MODE::CONTROLLED,{15,B::HIGH,bool(i)},{25000,20000},s)||s.next.drive)return false;
  if(!B::step(B::MODE::CONTROLLED,{15,B::TARGET,bool(i)},{25000,20000},s)||s.next.drive!=bool(i))return false;
 }
 return B::RELEASE_HOLD&&!B::NATIVE_QUALIFIED&&!B::CLINICAL_USE;
}
static_assert(regression());
int main(){
 if(!regression())return 1;
 for(unsigned m=0;m<2;++m){
  B::STATE x{};bc_state y{};B::SAMPLE a{};bc_sample b{};
  for(unsigned k=0;k<16;++k){
   if(!B::step(static_cast<B::MODE>(m),x,{25000,20000},a)||!bc_step(m,y,{25000,20000},&b))return 2;
   if(a.next.tick!=b.next.tick||a.next.v!=b.next.v||unsigned(a.next.drive)!=b.next.drive||
      a.environment.dry_mC!=b.environment.dry_mC||a.environment.wet_mC!=b.environment.wet_mC||
      a.source!=b.source||a.current!=b.current||a.charge!=b.charge||a.energy!=b.energy||
      a.source_power!=b.source_power||a.resistor_power!=b.resistor_power||
      a.capacitor_power!=b.capacitor_power||a.fu!=b.fu||a.error!=b.error||a.earth!=b.earth)return 3;
   x=a.next;y=b.next;
  }
 }
 return 0;
}
