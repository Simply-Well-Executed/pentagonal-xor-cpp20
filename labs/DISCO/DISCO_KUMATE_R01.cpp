/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DISCO_KUMATE_R01.hpp"
namespace D=GLONASS::DISCO_KUMATE_R01;
namespace K=D::K;
constexpr D::RECORD record(unsigned code) noexcept {
 D::RECORD r{};r.context={1,2,3,1};
 for(unsigned i=0;i<5;++i){
  const auto v=static_cast<D::VERDICT>(code%3);code/=3;
  r.layer[i]={static_cast<D::LEVEL>(i),r.context,v,
   v==D::VERDICT::UNKNOWN?0ULL:100ULL+i,
   v==D::VERDICT::UNKNOWN?0ULL:200ULL+i};
 }
 return r;
}
constexpr bool fixtures() noexcept {
 D::U h=0;
 if(!D::hawk(2,h)||h!=65518ULL||!D::hawk(5,h)||h!=152587889995ULL||
 !D::hawk(8,h)||h!=281474976706552ULL||
 !D::hawk(9,h)||h!=1853020188845271ULL||
 !D::hawk(16,h)||h!=18446744073709486064ULL||D::hawk(17,h)||
 h!=18446744073709486064ULL||D::hawk(1,h))return false;
 D::ORBITALS o{};if(!D::orbitals(3,2,o)||o.spatial!=5||o.spin_capacity!=10||D::orbitals(2,2,o))return false;
 D::CUP c{};if(!D::cup(20,3,0,10,2,2,c)||c.x2!=12||c.y2!=0||c.py!=-40||c.energy2!=818||
 D::cup(20,3,0,10,2,3,c)||c.y2!=0)return false;
 D::UV u{};D::XYZ p{};
 if(!D::hex({8,3,2},u)||u.u!=6||u.v!=1||!D::unhex(u,p)||p.x!=8||p.y!=3||p.z!=2||
 D::unhex({8,-8},p)||p.x!=8)return false;
 auto r=record(121); // ternary 11111
 auto s=K::START(2);
 if(D::assess(r).status!=D::STATUS::ELIGIBLE||!D::launch(s,r.context,r)||
 !D::land(s,r.context,r)||K::COUNT(s,K::PHASE::COMPLETE)!=1)return false;
 auto bad=r;bad.layer[1].evidence=bad.layer[0].evidence;
 if(D::assess(bad).status!=D::STATUS::INVALID)return false;
 auto unknown=record(0);auto fresh=K::START(2);
 if(D::launch(fresh,unknown.context,unknown)||K::COUNT(fresh,K::PHASE::QUEUED)!=15)return false;
 auto wrong=r.context;wrong.revision++;
 if(D::launch(fresh,wrong,r)||!D::launch(fresh,r.context,r))return false;
 auto fail=r;fail.layer[4].verdict=D::VERDICT::FAIL;
 if(!D::land(fresh,r.context,fail)||K::COUNT(fresh,K::PHASE::FAILED)!=1)return false;
 D::JIG j{};j.context=r.context;j.quaser=D::L::unpack(7,1);j.Q={3,D::T::FS_PER_SECOND-1};
 j.clock_source=7;j.interval_fs=1;j.first=D::POLARITY::VAMPIRE;
 for(unsigned i=0;i<9;++i)j.operand[i]=i+1; // synthetic IDs only
 D::SLOT first{},last{};
 if(!D::schedule(j,0,first)||!D::schedule(j,8,last)||first.due.seconds!=4||
 last.due.femtoseconds!=8||first.polarity!=last.polarity||last.operand!=9||
 D::schedule(j,9,last)||last.index!=8)return false;
 j.Q={~D::T::U(0),D::T::FS_PER_SECOND-1};
 if(D::schedule(j,0,last))return false;
 D::ANGLE a{};return D::angle(D::OPCODE::EQUALIZER,a)&&a.radians==18;
}
static_assert(fixtures());
bool exhaustive() noexcept {
 unsigned eligible=0,hold=0,fail=0,points=0,seen[17][17]{};
 for(unsigned code=0;code<243;++code){
  const auto r=record(code);const auto v=D::assess(r);
  unsigned f=0,u=0,p=0;
  for(unsigned i=0;i<5;++i){
   const auto w=r.layer[i].verdict;
   if(w==D::VERDICT::FAIL)f|=1u<<i;
   if(w==D::VERDICT::UNKNOWN)u|=1u<<i;
   if(p==i&&w==D::VERDICT::PASS)++p;
  }
  if(v.fail_mask!=f||v.unknown_mask!=u||v.prefix!=p)return false;
  if(v.status==D::STATUS::ELIGIBLE)++eligible;
  else if(v.status==D::STATUS::HOLD)++hold;
  else if(v.status==D::STATUS::CONTRADICTED)++fail;
  else return false;
 }
 for(int x=0;x<9;++x)for(int y=0;y<9;++y)for(int z=0;z<9;++z){
  D::UV u{};D::XYZ p{};
  if(!D::hex({x,y,z},u)){if(x==8||y==8||z==8)return false;continue;}
  if(!D::unhex(u,p)||p.x!=x||p.y!=y||p.z!=z||++seen[u.u+8][u.v+8]!=1)return false;
  ++points;
 }
 for(int u=-8;u<=8;++u)for(int v=-8;v<=8;++v){
  D::XYZ p{};if(D::unhex({u,v},p)!=(seen[u+8][v+8]==1))return false;
 }
 return eligible==1&&hold==31&&fail==211&&points==217;
}
int main(){return fixtures()&&exhaustive()?0:1;}
