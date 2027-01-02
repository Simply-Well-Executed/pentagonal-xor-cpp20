/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R04.hpp"
namespace F=GLONASS::BIOFIZZ::FLEC_R04;
constexpr bool boundary() noexcept {
 const F::PROFILE p{{1,2,3,4,5},17,{220000,100},48000,0,F::MIX::DIRECT};
 const F::FRAME x{{-32768,32767,0,-1}};
 F::PACKET w{},v{};F::FRAME recovered{};F::COEFF c{};F::INTERVAL f{};
 if(!F::coeff(p,c)||c.a!=1056000000000LL||c.b!=1000000000000LL||c.d!=2056000000000LL||
    !F::cutoff(p,f)||f.lo.n!=1000000000000000000ULL||
    f.lo.d!=138230092000000ULL||f.hi.d!=138230048000000ULL||
    !F::encode(F::MODE::GOLDEN,p,x,w)||!F::encode(F::MODE::VAMPIRE,p,x,v)||
    !F::same(w,v)||!F::restore(p,w,recovered)||!F::pipi(p,x,w))return false;
 if(w.bytes[0]!='F'||w.bytes[1]!='L'||w.bytes[2]!='C'||w.bytes[3]!='4'||
    w.bytes[4]!=1||w.bytes[5]!=0||w.bytes[6]!=4||w.bytes[7]!=0||
    F::get(w,56,4)!=48000||F::get(w,60,8)!=220000)return false;
 for(unsigned i=0;i<F::HEADER;++i){
  auto bad=w;bad.bytes[i]^=1;
  if(F::restore(p,bad,recovered)||recovered.x[0]!=x.x[0])return false;
 }
 auto bad=w;bad.bytes[F::HEADER+3]=1;
 if(F::restore(p,bad,recovered))return false;
 bad=w;bad.bytes[F::HEADER+19]=128; // negative zero mix residual
 if(F::restore(p,bad,recovered))return false;
 bad=w;bad.bytes[F::PHASE]^=1;
 if(F::restore(p,bad,recovered))return false;
 auto other=p;other.A.route++;
 if(F::pipi(other,x,w))return false;
 other=p;other.rc.capacitance_pF=1000000000;
 if(F::encode(F::MODE::GOLDEN,other,x,w)||!F::same(w,v))return false;
 other=p;other.first_sample=~F::U(0);
 if(F::encode(F::MODE::GOLDEN,other,x,w)||!F::same(w,v))return false;
 if(F::encode(static_cast<F::MODE>(2),p,x,w)||!F::same(w,v))return false;
 if(F::put(w,F::SIZE-1,2,1)||F::put(w,0,1,256)||!F::same(w,v))return false;
 F::L z=99;
 if(F::decompand({0,true,{}},z)||z!=99||F::decompand({720,false,{}},z)||z!=99||
    F::decompand({256,false,{16,0}},z)||z!=99||
    F::decompand({256,false,{1,1}},z)||z!=99)return false;
 F::STEP s{};const F::COEFF tie{F::L(F::PS),F::L(F::PS),F::L(2*F::PS)};
 if(!F::filter(F::MODE::GOLDEN,tie,0,1,s)||s.y!=1||s.residual!=-F::L(F::PS)||
    !F::inverse_filter(tie,0,s,z)||z!=1)return false;
 if(!F::filter(F::MODE::VAMPIRE,tie,0,-1,s)||s.y!=-1||s.residual!=F::L(F::PS)||
    !F::inverse_filter(tie,0,s,z)||z!=-1)return false;
 const F::PROFILE maxp{{1,2,3,4,5},~F::U(0)-4,{500000,1000},192000,-32768,F::MIX::PREVIOUS_AVERAGE};
 return F::encode(F::MODE::GOLDEN,maxp,x,w)&&F::pipi(maxp,x,w);
}
static_assert(boundary());
int main(){
 unsigned codes=0,frames=0;
 for(F::L x=-32768;x<=32767;++x){
  F::COMP c{};F::L r=0,base=0;
  if(!F::compand(x,c)||!F::decompand(c,r)||r!=x||!F::expand(c.code,c.negative,base))return 1;
  if(F::mag(x-base)>127||F::mag(base)>F::mag(x))return 2;
  const F::U a=F::mag(x);
  const F::U step=a<256?1:a<4096?16:128;
  if(F::mag(base)!=(a/step)*step)return 3; // independent floor-level oracle
  ++codes;
 }
 constexpr unsigned rates[]={44100,48000,96000,192000};
 constexpr F::U caps[]={10,100,1000};
 for(unsigned rate:rates)for(F::U cap:caps)for(unsigned mix=0;mix<2;++mix)
 for(F::L initial=-1;initial<=1;++initial){
  const F::PROFILE p{{1,2,3,4,5},17,{220000,cap},rate,initial,static_cast<F::MIX>(mix)};
  const F::FRAME x{{32767,-32768,256,-4097}};
  F::PACKET w{},v{};
  if(!F::encode(F::MODE::GOLDEN,p,x,w)||!F::encode(F::MODE::VAMPIRE,p,x,v)||
     !F::same(w,v)||!F::pipi(p,x,w))return 4;
  ++frames;
 }
 return codes==65536&&frames==72&&boundary()&&F::fixture()&&F::RELEASE_HOLD?0:5;
}
