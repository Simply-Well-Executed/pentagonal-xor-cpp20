/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
#ifndef BIOFIZZ_CROWN_C7_R01_H
#define BIOFIZZ_CROWN_C7_R01_H
/* Supplemental C11 witness, does not redefine historical BIOFIZZ C7 stations. */
typedef long long bc_l;
typedef struct {unsigned tick;bc_l v;unsigned drive;} bc_state;
typedef struct {bc_l dry_mC,wet_mC;} bc_env;
typedef struct {
 bc_state next;bc_env environment;
 bc_l source,current,charge,energy,source_power,resistor_power,capacitor_power,fu,error,earth;
} bc_sample;
static inline int bc_step(unsigned mode,bc_state old,bc_env e,bc_sample* out) {
 bc_sample n;bc_l u,v,i;unsigned on;
 if(!out||mode>1||old.tick>=16||old.drive>1||old.v<0||old.v>327680000LL||
 old.v%(1LL<<(16-old.tick))||e.dry_mC< -40000||e.dry_mC>60000||
 e.wet_mC< -40000||e.wet_mC>e.dry_mC)return 0;
 on=old.drive;
 if(mode==0||old.v<=190054400LL)on=1;
 else if(old.v>=203161600LL)on=0;
 u=on?327680000LL:0;
 v=old.v/2+u/2;i=v-old.v;
 n.next.tick=old.tick+1;n.next.v=v;n.next.drive=on;n.environment=e;
 n.source=u;n.current=i;n.charge=v;n.energy=v*v;n.source_power=u*i;
 n.resistor_power=i*i;n.capacitor_power=v*i;n.fu=100*v;n.error=196608000LL-v;n.earth=0;
 *out=n;return 1;
}
#endif
