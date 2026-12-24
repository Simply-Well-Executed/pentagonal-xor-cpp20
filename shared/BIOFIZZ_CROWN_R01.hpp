/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
#pragma once
namespace GLONASS::BIOFIZZ::CROWN_R01 {
using L=long long;
// Exact integer numerators, bounded 16-step backward-Euler RC teaching model.
// S divides voltages (mV), currents (uA), charges (uC); 2*S*S divides energy (nJ).
// S*S divides power (nW); 5000*S divides Fu numerator. No biological interface.
inline constexpr L S=65536, SUPPLY=5000*S, R_OHM=1000, C_UF=1000,
 DT_S=1, TAU_S=1, F_HZ=300, PERIOD_NUM=1, PERIOD_DEN=300,
 TARGET=3000*S, LOW=2900*S, HIGH=3100*S, ENERGY_DEN=2*S*S, POWER_DEN=S*S;
inline constexpr unsigned LIMIT=16;
inline constexpr bool RELEASE_HOLD=true, NATIVE_QUALIFIED=false, CLINICAL_USE=false;
enum class MODE:unsigned {PASSIVE,CONTROLLED};
struct ENV {L dry_mC,wet_mC;};
struct STATE {unsigned tick;L v;bool drive;};
struct SAMPLE {
 STATE next; ENV environment; L source,current,charge,energy,source_power,
 resistor_power,capacitor_power,fu,error,earth;
};
constexpr bool valid(STATE x) noexcept {
 return x.tick<=LIMIT && x.v>=0 && x.v<=SUPPLY && x.v%(1LL<<(LIMIT-x.tick))==0;
}
constexpr bool valid(ENV e) noexcept {
 return e.dry_mC>=-40000 && e.dry_mC<=60000 &&
 e.wet_mC>=-40000 && e.wet_mC<=e.dry_mC;
}
// Input is a synthetic thermal observation only, not a gain or measured response.
constexpr bool step(MODE mode,STATE old,ENV e,SAMPLE& out) noexcept {
 if(static_cast<unsigned>(mode)>1 || !valid(old)||old.tick==LIMIT||!valid(e))return false;
 bool drive=mode==MODE::PASSIVE || old.drive;
 if(mode==MODE::CONTROLLED) {
  if(old.v<=LOW)drive=true;
  else if(old.v>=HIGH)drive=false;
 }
 const L u=drive?SUPPLY:0;
 const L v=(old.v+u)/2, i=u-v;
 // Bounds: |v|, |u|, |i| <= 327680000; products < 2^57.
 // I = (Vs - Vc)/R, Q = C*Vc, E = C*Vc^2/2, P = V*I.
 // Fixed R and C make mV numerically equal to uA (drop) and uC (charge).
 out={{old.tick+1,v,drive},e,u,i,v,v*v,u*i,i*i,v*i,100*v,TARGET-v,0};
 return true;
}
constexpr bool balance(STATE old,const SAMPLE& s) noexcept {
 if(!valid(old)||old.tick==LIMIT||!valid(s.next)||s.next.tick!=old.tick+1||
    !valid(s.environment)||s.source!=(s.next.drive?SUPPLY:0))return false;
 const L v=s.next.v,i=s.source-v,d=v-old.v;
 if(s.current!=i||s.charge!=v||s.energy!=v*v||s.source_power!=s.source*i||
    s.resistor_power!=i*i||s.capacitor_power!=v*i||s.fu!=100*v||
    s.error!=TARGET-v||s.earth!=0||d!=i)return false;
 // Backward Euler has a numerical dissipation term, not hidden physical leakage.
 return 2*(s.source_power-s.resistor_power)-(v*v-old.v*old.v)==d*d;
}
static_assert(SUPPLY*SUPPLY < (1LL<<57));
static_assert(TAU_S==R_OHM*C_UF/1000000);
}
