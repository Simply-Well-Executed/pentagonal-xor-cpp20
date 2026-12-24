/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
#include "../shared/BIOFIZZ_CROWN_C7_R01.h"
int main(void){
 bc_state x={0,0,0};bc_env e={25000,20000};bc_sample s={0};unsigned k;bc_state bad={0,1,0},zero={0,0,0},bad_drive={0,0,2};bc_env bad_env={20000,25000};
 /* Seven supplemental checks: old C7 remains separately qualified. */
 if(!bc_step(0,x,e,&s)||s.next.v!=163840000LL||s.current!=163840000LL)return 1;
 if(s.energy!=26843545600000000LL||s.charge!=s.next.v||s.earth!=0)return 2;
 for(k=0;k<16;++k){if(!bc_step(1,x,e,&s))return 3;x=s.next;}
 if(x.v!=218455000LL||bc_step(1,x,e,&s))return 4;
 s.energy=77;
 if(bc_step(0,bad,e,&s)||s.energy!=77)return 5;
 if(bc_step(0,zero,bad_env,&s)||s.energy!=77)return 6;
 if(bc_step(2,zero,e,&s)||bc_step(0,bad_drive,e,&s)||
 bc_step(0,zero,e,0)||s.energy!=77)return 7;
 return 0;
}
