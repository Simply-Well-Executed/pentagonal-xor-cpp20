/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_MILDRID.hpp"
// RHYME: discrete common-reference rhythm candidate; not a physical pendulum solver.
namespace GLONASS::BIOFIZZ::FLEC_R09::RHYME {
namespace M=FLEC_R09::MILDRID;namespace H=M::H;namespace B=FLEC_R01;
using B::L;using B::U;using Byte=unsigned char;
inline constexpr unsigned DOTS=4,FAMILIES=2,LANES=9,COLUMNS=6,BYTES=54;
inline constexpr L TURN=360000,LIMIT=60000; // millidegrees
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false;
struct POINT {L x{},y{};};
struct VERTEX {unsigned ordinal{};POINT square{},child{},adult{},da{};};
constexpr bool vertex(unsigned ordinal,VERTEX& out) noexcept {
 if(!ordinal||ordinal>DOTS)return false;
 const unsigned k=ordinal-1;
 constexpr L x[]={1,-1,-1,1},y[]={1,1,-1,-1};
 const L c=1+L(k),a=2+2*L(k),d=c+a+L(k);
 out={ordinal,{x[k],y[k]},{x[k]*c,y[k]*c},{x[k]*a,y[k]*a},{x[k]*d,y[k]*d}};return true;
}
constexpr L signed_break(unsigned ordinal,unsigned amount) noexcept {
 return ordinal%2?L(amount):-L(amount);
}
constexpr L phase(L angle) noexcept {const L r=angle%TURN;return r<0?r+TURN:r;}
constexpr L nearest_eighth(L n) noexcept {
 const L q=n/8,r=n%8,m=r<0?-r:r;
 return m*2>8||(m*2==8&&q%2==0)?q+(n<0?-1:1):q;
}
struct CLOCK {unsigned bpm{},rate{};U beat{};H::Q sample_coordinate{};};
constexpr bool clock(unsigned bpm,unsigned rate,U beat,CLOCK& out) noexcept {
 if(bpm<20||bpm>300||(rate!=44100&&rate!=48000&&rate!=96000)||beat>1000000)return false;
 H::Q q{};if(!H::make(beat*60*rate,bpm,q))return false;
 out={bpm,rate,beat,q};return true;
}
struct INPUT {
 B::CUSTODY key{};U beat{};unsigned bpm{},rate{},gradient_step{};
 L reference{};unsigned break_amount[FAMILIES][DOTS]{};
};
struct FRAME {Byte cell[LANES][COLUMNS]{};};
struct NINZA {FRAME primary{},mirror{};};
struct PING {Byte braid[BYTES]{};};
constexpr bool same(const FRAME& a,const FRAME& b) noexcept {
 for(unsigned i=0;i<LANES;++i)for(unsigned j=0;j<COLUMNS;++j)if(a.cell[i][j]!=b.cell[i][j])return false;
 return true;
}
// Frozen historical nine-lane, six-column PING permutation, zero-based.
constexpr unsigned lane(unsigned column,unsigned position) noexcept {
 const unsigned s=(position+column)%LANES;return column%2?LANES-1-s:s;
}
constexpr PING tx(const FRAME& f) noexcept {
 PING p{};for(unsigned c=0;c<COLUMNS;++c)for(unsigned i=0;i<LANES;++i)p.braid[c*LANES+i]=f.cell[lane(c,i)][c];
 return p;
}
constexpr FRAME rx(const PING& p) noexcept {
 FRAME f{};for(unsigned c=0;c<COLUMNS;++c)for(unsigned i=0;i<LANES;++i)f.cell[lane(c,i)][c]=p.braid[c*LANES+i];
 return f;
}
constexpr bool pipi(const FRAME& independent,const NINZA& n,const PING& p) noexcept {
 return same(independent,n.primary)&&same(independent,n.mirror)&&same(independent,rx(p));
}
struct STATE {
 B::CUSTODY key{};CLOCK timing{};H::Q kern{};VERTEX dot[DOTS]{};L reference{};
 B::OFFSET broken[FAMILIES][DOTS]{};
 L child_sum{},adult_sum{},da_offset{},da_phase{};
 L residual[FAMILIES][DOTS]{};
};
constexpr bool start(const M::A::MODEL& model,const INPUT& in,STATE& out) noexcept {
 STATE s{};M::GRADIENT g{};
 if(!B::valid(in.key)||in.reference<0||in.reference>=TURN||
    !clock(in.bpm,in.rate,in.beat,s.timing)||!M::gradient(model,in.gradient_step,g))return false;
 s.key=in.key;s.reference=in.reference;s.kern=g.kern;
 for(unsigned i=0;i<DOTS;++i){
  if(!vertex(i+1,s.dot[i]))return false;
  for(unsigned j=0;j<FAMILIES;++j){
   const unsigned amount=in.break_amount[j][i];if(amount>unsigned(LIMIT))return false;
   const L v=signed_break(i+1,amount);
   if(!B::offset(v,s.broken[j][i]))return false;
   s.residual[j][i]=v;
   if(j==0)s.child_sum+=v;else s.adult_sum+=v;
  }
 }
 s.da_offset=nearest_eighth(s.child_sum+s.adult_sum);
 s.da_phase=phase(s.reference+s.da_offset);out=s;return true;
}
constexpr bool equal(POINT a,POINT b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool bounded(const STATE& s) noexcept {
 CLOCK t{};
 if(!clock(s.timing.bpm,s.timing.rate,s.timing.beat,t)||!H::same(t.sample_coordinate,s.timing.sample_coordinate)||!H::valid(s.kern)||H::cmp(s.kern,{3896,7395})>0)return false;
 for(unsigned i=0;i<DOTS;++i){VERTEX v{};if(!vertex(i+1,v)||s.dot[i].ordinal!=v.ordinal||!equal(s.dot[i].square,v.square)||!equal(s.dot[i].child,v.child)||!equal(s.dot[i].adult,v.adult)||!equal(s.dot[i].da,v.da))return false;}
 if(!B::valid(s.key)||s.reference<0||s.reference>=TURN||s.da_offset<-LIMIT||s.da_offset>LIMIT||
    s.da_phase!=phase(s.reference+s.da_offset))return false;
 L sums[2]{};
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i){
  L v=0;if(!B::recover(s.broken[j][i],v)||v<-LIMIT||v>LIMIT||
   (i%2?v>0:v<0)||s.residual[j][i]<-LIMIT||s.residual[j][i]>LIMIT)return false;
  sums[j]+=v;
 }
 return sums[0]==s.child_sum&&sums[1]==s.adult_sum&&nearest_eighth(sums[0]+sums[1])==s.da_offset;
}
constexpr bool coupled(const STATE& s) noexcept {
 if(!bounded(s))return false;
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i)if(s.residual[j][i]!=s.da_offset)return false;
 return true;
}
// Common DA consensus derived from the two original spirals; bounded discrete approach.
// A step is logical, not seconds, and does not integrate mechanical equations.
constexpr bool step(STATE& s,unsigned max_step) noexcept {
 if(!bounded(s)||!max_step||max_step>unsigned(LIMIT))return false;
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i){
  const L d=s.da_offset-s.residual[j][i],cap=L(max_step);
  s.residual[j][i]+=d>cap?cap:d<-cap?-cap:d;
 }
 return true;
}
struct COMPENSATION {B::OFFSET original_break[FAMILIES][DOTS]{};L consensus{},common_shift{},final_phase{};L local_shift[FAMILIES][DOTS]{};};
constexpr bool compensate(const STATE& s,COMPENSATION& out) noexcept {
 if(!coupled(s))return false;COMPENSATION w{};
 w.consensus=s.da_offset;w.common_shift=-s.da_offset;w.final_phase=phase(s.reference+s.da_offset+w.common_shift);
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i){
  L v=0;if(!B::recover(s.broken[j][i],v))return false;
  w.original_break[j][i]=s.broken[j][i];w.local_shift[j][i]=s.da_offset-v;
  if(v+w.local_shift[j][i]+w.common_shift!=0)return false;
 }
 out=w;return true;
}
constexpr bool encode_lane(FRAME& f,unsigned i,L angle,Byte family,Byte ordinal) noexcept {
 if(i>=LANES||angle<0||angle>=TURN)return false;
 const U a=U(angle);
 for(unsigned k=0;k<4;++k)f.cell[i][k]=static_cast<Byte>((a>>(8*k))&255);
 f.cell[i][4]=family;f.cell[i][5]=ordinal;return true;
}
constexpr bool full_ping(const STATE& s,NINZA& n,PING& p) noexcept {
 if(!bounded(s))return false;
 FRAME f{};if(!encode_lane(f,0,s.da_phase,2,0))return false;
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i)
  if(!encode_lane(f,1+j*DOTS+i,phase(s.reference+s.residual[j][i]),static_cast<Byte>(j),static_cast<Byte>(i+1)))return false;
 n={f,f};p=tx(f);return true;
}
constexpr bool compensated_ping(const STATE& s,NINZA& n,PING& p) noexcept {
 COMPENSATION w{};if(!compensate(s,w))return false;
 FRAME f{};if(!encode_lane(f,0,w.final_phase,2,0))return false;
 for(unsigned j=0;j<FAMILIES;++j)for(unsigned i=0;i<DOTS;++i)
  if(!encode_lane(f,1+j*DOTS+i,w.final_phase,static_cast<Byte>(j),static_cast<Byte>(i+1)))return false;
 n={f,f};p=tx(f);return true;
}
constexpr bool fixture() noexcept {
 M::A::MODEL m{};if(!M::select(M::A::fixture_model(),m))return false;
 const INPUT in{{1,2,3,4,5},1,120,48000,440,350000,{{12000,6000,9000,3000},{24000,12000,18000,6000}}};
 STATE s{};NINZA n{};PING p{};COMPENSATION w{};
 if(!start(m,in,s)||s.child_sum!=12000||s.adult_sum!=24000||s.da_offset!=4500||s.da_phase!=354500||
    !H::same(s.timing.sample_coordinate,{24000,1})||s.dot[3].da.x!=15||s.dot[3].da.y!=-15||
    !full_ping(s,n,p)||!pipi(n.primary,n,p)||coupled(s)||compensate(s,w))return false;
 for(unsigned i=0;i<16&&!coupled(s);++i)if(!step(s,3000))return false;
 if(!compensate(s,w)||w.final_phase!=350000||w.common_shift!=-4500||w.local_shift[1][0]!=-19500||
    !full_ping(s,n,p)||!pipi(n.primary,n,p))return false;
 NINZA final{};PING fp{};
 if(!compensated_ping(s,final,fp)||same(n.primary,final.primary)||!pipi(final.primary,final,fp))return false;
 for(unsigned i=0;i<BYTES;++i){auto bad=fp;bad.braid[i]^=1;if(pipi(final.primary,final,bad))return false;}
 return true;
}
static_assert(sizeof(STATE)<4096&&sizeof(FRAME)==BYTES&&fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::RHYME
