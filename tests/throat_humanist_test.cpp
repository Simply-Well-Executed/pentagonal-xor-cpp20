/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/THROAT.hpp"
namespace t=swe::biology::throat;
namespace h=swe::humanist;
constexpr bool verify(){
 for(unsigned q=0;q<4;++q){
  t::VOICE v{{bool(q&2),bool(q&1)},200,17,true,false};
  auto r=t::PREVIOUS(t::NEXT(v));
  if(r.phase.state()!=q||r.frequency_hz!=200||r.amplitude!=17||!r.frequency_present||r.amplitude_present)return false;
  for(unsigned level=0;level<=23;++level){
   auto w=t::VISTA(v,level);
   if(!w.present||w.level!=level||w.coordinate!=(level?q^3u:q))return false;
  }
 }
 // Every symbol retains its raw coordinate, level, and endpoint.
 for(unsigned q=0;q<4;++q)for(unsigned level=0;level<=23;++level){
  const auto record=t::SYMBOL_TONGUE(q,level);
  if(!record.present||record.raw!=q||record.level!=level||
     static_cast<unsigned>(record.symbol)!=(level?q^3u:q)||!t::SYMBOL_ROUNDTRIP(record))return false;
  for(unsigned wrong=0;wrong<4;++wrong){
   auto modified=record;modified.symbol=static_cast<t::SYMBOL>(wrong);
   if(t::SYMBOL_ROUNDTRIP(modified)!=(wrong==static_cast<unsigned>(record.symbol)))return false;
  }
 }
 if(t::SYMBOL_TONGUE(4,0).present||t::SYMBOL_ROUNDTRIP({}))return false;
 for(unsigned i=0;i<2;++i){
  t::FLOW f{static_cast<t::BREATH>(i),true};
  auto r=t::REVERSE(f);auto s=t::REVERSE(r);
  if(!r.present||r.direction==f.direction||!s.present||s.direction!=f.direction)return false;
 }
 if(t::REVERSE({}).present)return false;
 constexpr int v[]{-1000001,-1000000,-1,0,1,1000000,1000001};
 for(int x:v)for(int y:v)for(int z:v){
  t::TONGUE a{x,y,z};auto b=t::BIAS(a);
  bool want=x>=-1000000&&x<=1000000&&y>=-1000000&&y<=1000000&&z>=-1000000&&z<=1000000;
  if(b.present!=want)return false;
  if(want&&(!t::BIAS(b.value).present||!t::same(t::BIAS(b.value).value,a)))return false;
 }
 for(unsigned mask=0;mask<1024;++mask)for(unsigned n=0;n<11;++n){
  bool complete=true;for(unsigned i=0;i<9&&i<=n;++i)if(!(mask&(1u<<i)))complete=false;
  auto want=(mask>=512||n>=10)?t::STATUS::INVALID:complete?t::STATUS::READY:t::STATUS::HOLD;
  if(t::REVIEW({mask},static_cast<t::OBSERVATION>(n))!=want)return false;
 }
 for(unsigned m=0;m<16;++m)if(t::acoustic_comparison_ready({bool(m&1),bool(m&2),bool(m&4),bool(m&8)})!=(m==15))return false;
 for(unsigned p=0;p<7;++p)for(unsigned c=0;c<4;++c)for(unsigned a=0;a<2;++a)for(unsigned b=0;b<2;++b){
  h::PRACTUM x{static_cast<h::PHASE>(p),static_cast<h::CHOICE>(c),bool(a),bool(b)};
  bool allowed=p<5&&c==1&&a&&b;
  if(x.PARTICIPATE()!=allowed)return false;
  auto y=h::NEXT(x);
  if(static_cast<unsigned>(y.phase)!=(allowed?p+1:p)||static_cast<unsigned>(y.choice)!=(allowed?0:c)||y.accessible!=x.accessible||y.comfortable!=x.comfortable)return false;
 }
 return true;
}
static_assert(verify());
int main(){return verify()?0:1;}
