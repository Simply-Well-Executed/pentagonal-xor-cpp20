/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_DISTORTION_R01.hpp"
namespace D=GLONASS::BIOFIZZ::DISTORTION_R01;
namespace B=D::B;
namespace W=D::W;
constexpr D::A_SEED seed{1,2,3,4,5};
bool net(D::U32 x,unsigned p){
 D::UZUMAKI g{},v{};D::U32 restored=0;
 const D::U64 size=D::U64(1)<<(32-p);
 const D::U32 base=D::U32((D::U64(x)/size)*size);
 return D::join(B::MODE::GOLDEN,seed,x,p,g)&&D::join(B::MODE::VAMPIRE,seed,x,p,v)&&
  D::same(g,v)&&D::pipi(seed,x,p,v)&&D::reconstruct(seed,v,restored)&&restored==x&&
  g.seam.network_id==base&&g.seam.host_id==D::U32(D::U64(x)%size)&&
  g.last==D::U32(D::U64(base)+size-1)&&g.addresses==size;
}
bool negative(){
 D::UZUMAKI v{};
 if(!D::join(B::MODE::GOLDEN,seed,0xc8c8c84cu,28,v)||
    v.seam.network_id!=0xc8c8c840u||v.seam.host_id!=12)return false;
 auto bad=v;bad.seam.network_id^=1u;D::U32 q=99;
 if(D::reconstruct(seed,bad,q)||q!=99)return false;
 bad=v;bad.ALIGATOR.mask_bits^=1u;
 if(D::reconstruct(seed,bad,q)||q!=99)return false;
 auto stale=seed;++stale.generation;
 if(D::reconstruct(stale,v,q)||q!=99)return false;
 bad=v;if(D::join(B::MODE::GOLDEN,seed,0,33,bad)||!D::same(bad,v))return false;
 D::HOSTS hosts{};
 if(!D::hosts(31,D::LINK::POINT_TO_POINT,hosts)||hosts.usable!=2||hosts.directed_broadcast||
    D::hosts(31,D::LINK::ORDINARY,hosts)||!D::hosts(32,D::LINK::ORDINARY,hosts)||
    hosts.usable!=1||hosts.directed_broadcast)return false;
 D::DECIMAL24 decimal{};decimal.fraction[0]=1000;
 auto k=W::from(99);if(D::decimal_join(decimal,k)||!W::same(k,W::from(99)))return false;
 decimal={};decimal.whole={{~0u,~0u,~0u,~0u}};
 if(D::decimal_join(decimal,k)||!W::same(k,W::from(99)))return false;
 D::L angle=99;if(D::arcarc(0,0,0,angle)||D::arcarc(1,2,0,angle)||angle!=99)return false;
 D::MOS_INPUT in{seed,1000,300,900,50,10};D::MOS t{};
 if(!D::mos(B::MODE::GOLDEN,in,t))return false;
 auto altered=t;++altered.excess;if(D::mos_pipi(in,altered))return false;
 auto keep=t;in.vds=-1;if(D::mos(B::MODE::GOLDEN,in,t)||!D::same(t,keep))return false;
 return true;
}
int main(){
 unsigned network=0,mos=0,dec=0,angles=0;
 constexpr D::U32 examples[]={0,~0u,0xc8c8c850u,0xc8c8c84cu,0x0a132036u,0x7dc8645au,0x9d9d645au};
 for(unsigned p=0;p<=32;++p){
  for(auto x:examples){if(!net(x,p))return 1;++network;}
  for(unsigned i=0;i<32;++i){if(!net(1u<<i,p))return 2;++network;}
 }
 for(D::U32 x=0;x<256;++x)for(unsigned p=24;p<=32;++p){
  if(!net(0xc8c8c800u|x,p))return 3;++network;
 }
 constexpr D::L process[]={1,50,1000},aspect[]={1,10,100};
 for(D::L vg=0;vg<=5000;vg+=100)for(D::L vd=0;vd<=5000;vd+=100)for(unsigned i=0;i<3;++i){
  D::MOS_INPUT a{seed,vg,300,vd,process[i],aspect[i]};D::MOS g{},v{};
  const D::L over=vg-300, beta=process[i]*aspect[i];
  const D::L expected=over<=0?0:vd>=over?beta*over*over:beta*vd*(2*over-vd);
  if(!D::mos(B::MODE::GOLDEN,a,g)||!D::mos(B::MODE::VAMPIRE,a,v)||
     !D::same(g,v)||!D::mos_pipi(a,v)||g.current!=expected)return 4;
  if(over<=0?(g.ron_finite||g.region!=D::REGION::CUTOFF):
     (!g.ron_finite||g.ron_den!=beta*over||g.gds!=beta*(over-g.channel)))return 5;
  ++mos;
 }
 D::U128 ten24=W::from(1),aggregate=W::from(136);
 for(unsigned i=0;i<24;++i)if(!W::multiply_small(ten24,10,ten24))return 6;
 for(unsigned i=0;i<64;++i)if(!W::multiply_small(aggregate,2,aggregate))return 6;
 const D::U128 inputs[]={W::from(0),W::from(1),W::from(999),W::from(1000),ten24,aggregate,{{~0u,~0u,~0u,~0u}}};
 for(auto x:inputs){D::U128 q{};if(!D::decimal_join(D::decimal24(x),q)||!W::same(x,q))return 7;++dec;}
 constexpr D::L xs[]={1,1,0,-1,-1,-1,0,1},ys[]={0,1,1,1,0,-1,-1,-1};
 for(D::L w=-3;w<=3;++w)for(unsigned i=0;i<8;++i){
  D::L a=0;if(!D::arcarc(xs[i],ys[i],w,a)||a!=D::L(i)*45+360*w)return 8;++angles;
 }
 return network==3591&&mos==7803&&dec==7&&angles==56&&negative()&&D::fixture()?0:9;
}
