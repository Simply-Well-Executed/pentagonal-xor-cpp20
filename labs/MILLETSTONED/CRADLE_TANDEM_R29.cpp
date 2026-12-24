/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_PERFECT_LONGA_TANDEM_R29.hpp"
namespace T=SWE::DONBASS::BUF33::TANDEM_R29;
namespace C=T::C;namespace R=T::R;
using S=T::STATUS;
int main(){
 using M=T::MODEL<2>;M::SOURCE a{};M::LONGA v{};C::BUDGET budget{};
 a.x.magnitude.limb[0]=10;a.y.magnitude.limb[0]=12;a.z.magnitude.limb[0]=10;
 a.Q.numerator.limb[0]=12;a.Q.denominator.limb[0]=100;a.Q.negative=true;
 if(M::construct(budget,a,v)!=S::INVALID)return 1;
 a.q_supplied=true;
 if(M::construct(budget,a,v)!=S::EXACT||v.radius_squared.limb[0]!=344)return 2;
 M::TERM t{};
 if(!M::term(v,M::LANE::SCALAR,t)||!t.negative||t.a.limb[0]!=1||
 t.b.limb[0]!=100||t.c.limb[0]!=12||t.d.limb[0]!=344)return 3;
 if(!M::term(v,M::LANE::X,t)||!t.negative||t.a.limb[0]!=10||
 !M::term(v,M::LANE::Y,t)||t.a.limb[0]!=12||
 !M::term(v,M::LANE::Z,t)||t.a.limb[0]!=10)return 4;
 auto other=a;other.y.negative=true;
 M::LONGA w{};
 if(M::construct(budget,other,w)!=S::EXACT||!M::term(w,M::LANE::Y,t)||t.negative)return 5;
 if(M::audit(budget,a,v)!=S::EXACT||M::audit(budget,other,v)!=S::MISMATCH)return 6;
 auto bad=v;bad.radius_squared.limb[0]=345;
 if(M::audit(budget,a,bad)!=S::MISMATCH)return 7;
 other=a;other.Q.numerator={};other.Q.negative=false;
 if(M::construct(budget,other,v)!=S::SINGULAR||v.radius_squared.limb[0]!=344)return 8;
 other=a;other.x={};other.y={};other.z={};
 if(M::construct(budget,other,v)!=S::SINGULAR)return 9;
 T::H::S::Register reg{};
 if(!M::read_block(v,T::H::FIELD::Q_NUMERATOR,0,reg)||reg.bits!=512||reg.limb[0]!=12)return 10;
 R::RATIONAL<2> mm{};mm.numerator.limb[0]=127;
 T::RULER<2> ruler{};
 if(T::ruler(budget,mm,T::UNIT::MILLIMETRE,T::UNIT::INCH,ruler)!=S::EXACT||
 ruler.result.numerator.limb[0]!=635||ruler.result.denominator.limb[0]!=127||
 ruler.Q.numerator.limb[0]!=127||ruler.Q.denominator.limb[0]!=5)return 11;
 R::RATIONAL<2> inch{};inch.numerator.limb[0]=5;
 if(T::ruler(budget,inch,T::UNIT::INCH,T::UNIT::MILLIMETRE,ruler)!=S::EXACT||
 ruler.result.numerator.limb[0]!=635||ruler.result.denominator.limb[0]!=5)return 12;
 R::RATIONAL<2> q{};q.numerator.limb[0]=3;q.denominator.limb[0]=2;
 T::PLAN p{};
 if(T::plan(budget,4096,q,p)!=S::EXACT||p.reserved!=6144)return 13;
 if(T::plan(budget,5,q,p)!=S::EXACT||p.reserved!=8)return 14;
 if(T::plan(budget,T::CAP_BYTES,q,p)!=S::CAPACITY||p.reserved!=8)return 15;
 T::BUFFER<16> buffer{};const unsigned char payload[5]={1,2,3,4,5};
 unsigned char byte=99;
 if(buffer.CPY(payload)||buffer.read(0,byte)||byte!=99)return 16;
 auto forged=p;forged.reserved=9;
 if(buffer.JMP(budget,forged)!=S::MISMATCH||buffer.reserved())return 17;
 if(buffer.JMP(budget,p)!=S::EXACT||buffer.reserved()!=8||buffer.written()||
 buffer.read(0,byte))return 18;
 const unsigned char excess[9]={};
 if(buffer.CPY(excess)||buffer.written()||!buffer.CPY(payload)||buffer.written()!=5)return 19;
 for(unsigned i=0;i<5;++i)if(!buffer.read(i,byte)||byte!=payload[i])return 20;
 if(buffer.read(5,byte)||buffer.CPY(payload)||buffer.JMP(budget,p)!=S::INVALID)return 21;
 C::BUDGET stop{};for(unsigned i=0;i<4096;++i)if(stop.admit(C::OP::ADD)!=C::STEP::EXACT)return 22;
 if(M::construct(stop,a,v)!=S::O_LIMIT||v.radius_squared.limb[0]!=344||!stop.stopped())return 23;
 return T::TANDEM_NUMERATOR_CONFIRMED||T::NATIVE_QUALIFIED||!T::RELEASE_HOLD?24:0;
}
