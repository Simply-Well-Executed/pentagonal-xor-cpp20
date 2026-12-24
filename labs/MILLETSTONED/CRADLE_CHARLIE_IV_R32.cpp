/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_MAXIMUM_RESILIENCY_R30.hpp"
// Synthetic educational quadratic exercise ONLY. No real observation recovery,
// operational control, physical coordinates or replacement of COREAO evidence.
namespace M=SWE::DONBASS::BUF33::MAXIMUM_RESILIENCY_R30;
namespace C=M::C;
namespace V=M::V;
namespace CHARLIE_IV {
enum class MODE:unsigned { PASS,FAIL,UNKNOWN,RECOVERED };
struct CELL {MODE mode{MODE::UNKNOWN};long long numerator{};unsigned denominator{1};
 unsigned anchor_a{25},anchor_c{25};};
struct DISPLAY {CELL cell[25]{};unsigned recovered{};};
inline constexpr char RECOVERED_COLOR[]="#FF1493";
// Toy coordinates: vista ordinal 1..5, separate toy curve per route.
// Known leading coefficient a=1, integer PASS samples bounded +/-1000.
constexpr long long x(unsigned i) noexcept {return static_cast<long long>(i/5)+1;}
constexpr bool candidate(const C::COREAO& in,const long long (&y)[25],
 unsigned i,CELL& out) noexcept {
 if(in.witness[i].state!=V::STATUS::FAIL)return false;
 unsigned a=25,c=25;
 for(unsigned j=i%5;j<25;j+=5){
  if(in.witness[j].state!=V::STATUS::PASS)continue;
  if(a==25)a=j;else if(c==25)c=j;
 }
 if(c==25)return false;
 const auto A=x(a),B=x(i),D=x(c),den=D-A;
 // CALCU: (D-B)+(B-A)=den. CALCI: exact numerator of Q.
 const auto n=(D-B)*y[a]+(B-A)*y[c]+den*(B-A)*(B-D);
 // Check every original PASS on this declared toy curve against both anchors.
 for(unsigned j=i%5;j<25;j+=5)if(in.witness[j].state==V::STATUS::PASS){
  const auto X=x(j);
  if(den*y[j]!=(D-X)*y[a]+(X-A)*y[c]+den*(X-A)*(X-D))return false;
 }
 // ZED: attach Q to the original target index; do not modify original FAIL.
 out={MODE::RECOVERED,n,static_cast<unsigned>(den),a,c};return true;
}
// Bounded recursive traversal. Recovered displays never become input anchors.
constexpr void scan(const C::COREAO& in,const long long (&y)[25],unsigned i,
 DISPLAY& out) noexcept {
 if(i==25)return;
 auto& z=out.cell[i];
 const auto s=in.witness[i].state;
 z.mode=s==V::STATUS::PASS?MODE::PASS:s==V::STATUS::FAIL?MODE::FAIL:MODE::UNKNOWN;
 if(s==V::STATUS::PASS)z.numerator=y[i];
 if(candidate(in,y,i,z))++out.recovered;
 scan(in,y,i+1,out);
}
constexpr bool display(const C::COREAO& in,const long long (&y)[25],
 const C::BUDGET& budget,DISPLAY& out) noexcept {
 M::REPORT r{};
 if(!M::evaluate(in,budget,r)||r.state==M::STATE::O_LIMIT||
    r.state==M::STATE::LOCALITY_FAIL)return false;
 for(unsigned i=0;i<25;++i)if(in.witness[i].state==V::STATUS::PASS&&
   (y[i]<-1000||y[i]>1000))return false;
 DISPLAY next{};scan(in,y,0,next);out=next;return true;
}
// Separate bounded toy arithmetic; not a R25 operation-budget accounting proof.
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
namespace T=CHARLIE_IV;
constexpr C::COREAO baseline() noexcept {
 C::COREAO c{};c.context={1,2,3,true,-18};V::J::construct(c.reasonable);
 unsigned i=0;for(auto v:V::VIEWS)for(auto k:V::ROUTES){
 ++i;c.witness[i-1]={v,k,c.context,V::STATUS::PASS,i};}
 return c;
}
constexpr bool fixture() noexcept {
 auto c=baseline();long long y[25]{};
 for(unsigned i=0;i<25;++i)y[i]=(T::x(i)+1)*(T::x(i)+1)+i%5;
 // Two affected VISTAs, with extrapolation targets.
 c.witness[0].state=V::STATUS::FAIL;c.witness[5].state=V::STATUS::FAIL;
 c.witness[1].state=V::STATUS::UNKNOWN;y[0]=-999;y[5]=-998;y[1]=-997;
 C::BUDGET b{};T::DISPLAY d{};
 if(!T::display(c,y,b,d)||d.recovered!=2||
 d.cell[0].mode!=T::MODE::RECOVERED||d.cell[0].numerator!=4LL*d.cell[0].denominator||
 d.cell[5].numerator!=9LL*d.cell[5].denominator||
 d.cell[1].mode!=T::MODE::UNKNOWN||d.cell[1].anchor_a!=25||
 c.witness[0].state!=V::STATUS::FAIL||y[0]!=-999)return false;
 // Conflicting third original PASS: no pink candidate for either target.
 ++y[20];if(!T::display(c,y,b,d)||d.recovered||d.cell[0].mode!=T::MODE::FAIL)return false;
 // A third affected VISTA remains a hard classification stop.
 c.witness[10].state=V::STATUS::UNKNOWN;
 if(T::display(c,y,b,d)||d.recovered)return false;
 // Independent toy interpolation case with anchors at 1 and 3.
 c=baseline();--y[20];y[0]=4;y[5]=9;y[1]=5;
 c.witness[5].state=V::STATUS::FAIL;y[5]=-998;
 if(!T::display(c,y,b,d)||d.recovered!=1||
 d.cell[5].anchor_a!=0||d.cell[5].anchor_c!=10||
 d.cell[5].numerator!=9LL*d.cell[5].denominator)return false;
 return true;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
