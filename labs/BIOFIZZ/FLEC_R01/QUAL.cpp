/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R01.hpp"
namespace F=GLONASS::BIOFIZZ::FLEC_R01;
constexpr bool negative() noexcept {
 F::SOURCE s{{1,2,3,4,5},7,{{{0,1,0,-1}},{{-32768,32767,1,-1}}}};
 F::TINASTAR t{};F::WAVE w{};F::SOURCE r{};
 if(!F::analyze(F::MODE::VAMPIRE,s,t)||!F::wave(s,w)||!F::unwave(w,s.A,s.first_frame,r)||!F::pipi(r,t))return false;
 // Independent known WAV bytes for 0,1,0,-1,-32768,32767,1,-1.
 constexpr unsigned char data[16]={0,0,1,0,0,0,255,255,0,128,255,127,1,0,255,255};
 for(unsigned i=0;i<16;++i)if(w.bytes[44+i]!=data[i])return false;
 if(F::get(w,4,4)!=52||F::get(w,40,4)!=16)return false;
 for(unsigned i=0;i<44;++i){auto b=w;b.bytes[i]^=1;if(F::unwave(b,s.A,7,r)||!F::pipi(r,t))return false;}
 auto b=w;b.bytes[44]^=1;
 if(!F::unwave(b,s.A,7,r)||F::pipi(r,t))return false; // Valid PCM is not authentication.
 auto a=s;a.A.route++;if(F::pipi(a,t))return false;
 a=s;a.first_frame++;if(F::pipi(a,t))return false;
 a=s;a.frame[0].x[0]=32768;
 if(F::analyze(F::MODE::GOLDEN,a,t)||!F::pipi(s,t))return false;
 if(F::analyze(static_cast<F::MODE>(2),s,t)||!F::pipi(s,t))return false;
 auto z=t;z.energy_by_bin[0]++;
 if(F::pipi(s,z))return false;
 z=t;z.frames[0].bin[3].re++;
 if(F::pipi(s,z))return false;
 F::L delta=99;
 if(F::recover({1,1},delta)||delta!=99||F::recover({-1,0},delta)||delta!=99)return false;
 F::GUARD g=F::GUARD::ZERO;
 if(F::soundwave({1,1},{2,3},g)||g!=F::GUARD::ZERO)return false;
 if(!F::soundwave({0,10},{11,20},g)||g!=F::GUARD::SEPARATED)return false;
 return F::soundwave({11,20},{0,12},g)&&g==F::GUARD::OVERLAP;
}
static_assert(negative());
int main(){
 unsigned count=0;
 for(F::L a=-2;a<=2;++a)for(F::L b=-2;b<=2;++b)
 for(F::L c=-2;c<=2;++c)for(F::L d=-2;d<=2;++d){
  F::SOURCE s{{1,2,3,4,5},7,{{{a,b,c,d}},{{d,c,b,a}}}};
  F::TINASTAR t{};F::WAVE w{};F::SOURCE r{};
  if(!F::analyze(F::MODE::GOLDEN,s,t)||!F::pipi(s,t)||!F::wave(s,w)||
     !F::unwave(w,s.A,s.first_frame,r)||!F::pipi(r,t))return 1;
  ++count;
 }
 return count==625&&negative()&&F::fixture()&&F::RELEASE_HOLD?0:2;
}
