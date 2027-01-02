/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_PAULASPASTAR.hpp"
namespace A=GLONASS::BIOFIZZ::FLEC_R09::PAULASPASTAR;
namespace H=A::H;
using A::L;using A::U;
int main(){
 const auto m=A::fixture_model();
 unsigned geometry=0,pools=0,masks=0,pcm=0,mutations=0;
 for(L x=1;x<=8;++x)for(L y=1;y<=8;++y)for(L z=1;z<=8;++z){
  auto v=m;v.lane[0].endpoint={x,0,0};v.lane[1].endpoint={0,y,0};v.lane[2].endpoint={0,0,z};
  v.lane[0].claimed_length2=U(x*x);v.lane[1].claimed_length2=U(y*y);v.lane[2].claimed_length2=U(z*z);
  A::GEOMETRY g{};
  if(!A::fathom(v,g)||g.determinant!=x*y*z||g.volume.n*6!=U(x*y*z)*g.volume.d||
     g.edge2[0]!=U(x*x+y*y)||g.edge2[1]!=U(y*y+z*z)||g.edge2[2]!=U(z*z+x*x)||
     g.equilateral!=(x==y&&y==z))return 1;
  ++geometry;
 }
 for(unsigned x=1;x<=4;++x)for(unsigned y=1;y<=4;++y)for(unsigned z=1;z<=4;++z){
  auto v=m;v.lane[0].weight=x;v.lane[1].weight=y;v.lane[2].weight=z;
  A::POOL p{};
  const U expected[3]={249ULL*x+139ULL*y+234ULL*z,115ULL*x+92ULL*y+179ULL*z,22ULL*x+246ULL*y+8ULL*z};
  if(!A::hydromancy(v,p)||p.weight!=x+y+z)return 2;
  for(unsigned j=0;j<3;++j)if(p.inventory[j]!=expected[j]||p.mean[j].n*p.weight!=expected[j]*p.mean[j].d)return 3;
  ++pools;
 }
 for(unsigned i=0;i<3;++i)for(unsigned k=0;k<32;++k){
  auto v=m;v.fusion.head[i].observed=k;
  if(A::valid(v)!=(k==31))return 4;
  ++masks;
 }
 constexpr L values[]={-32768,-19616,0,19616,32767};
 for(unsigned i=0;i<3;++i)for(L x:values){
  L s[3]={19616,-19616,0};s[i]=x;A::WITNESS w{};
  if(!A::compose(m,96000,880,48000,s,w)||!A::compare(m,96000,880,48000,s,w)||w.head[i].pcm.reconstructed!=x)return 5;
  ++pcm;
 }
 const L s[3]={19616,-19616,0};A::WITNESS w{};
 if(!A::compose(m,96000,880,48000,s,w))return 6;
 for(unsigned i=0;i<3;++i){
  auto a=w;a.lane[i].endpoint.x++;if(A::compare(m,96000,880,48000,s,a))return 7;++mutations;
  a=w;a.lane[i].weight++;if(A::compare(m,96000,880,48000,s,a))return 8;++mutations;
  a=w;a.head[i].pcm.restored.byte[0]^=1;if(A::compare(m,96000,880,48000,s,a))return 9;++mutations;
  a=w;a.head[i].lag.target++;if(A::compare(m,96000,880,48000,s,a))return 10;++mutations;
 }
 auto bad=m;bad.lane[1].identity=bad.lane[0].identity;if(A::valid(bad))return 11;
 bad=m;bad.lane[1].claimed_length2++;if(A::valid(bad))return 12;
 bad=m;bad.lane[1].from=999;if(A::valid(bad))return 13;
 bad=m;bad.lane[2].endpoint={3,3,0};bad.lane[2].claimed_length2=18;A::GEOMETRY g{};
 if(A::fathom(bad,g))return 14;
 return geometry==512&&pools==64&&masks==96&&pcm==15&&mutations==12&&A::fixture()&&A::RELEASE_HOLD?0:15;
}
