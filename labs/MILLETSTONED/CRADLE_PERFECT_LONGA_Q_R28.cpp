/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_PERFECT_LONGA_Q_R28.hpp"
namespace QL=SWE::DONBASS::BUF33::PERFECT_LONGA_Q_R28;
namespace C=QL::C;
namespace R=QL::R;
namespace S=QL::S;
using F=QL::FIELD;
using T=QL::STATUS;
int main(){
 using M=QL::MODEL<2>;M::SOURCE src{};M::LONGA v{};
 src.x.magnitude.limb[0]=3;src.y.magnitude.limb[0]=4;src.y.negative=true;
 src.z.magnitude.limb[0]=12;src.Q.numerator.limb[0]=2;src.Q.denominator.limb[0]=3;
 C::BUDGET b{};
 if(M::construct(b,src,v)!=T::INVALID||b.additions()!=0)return 1;
 src.q_supplied=true;
 if(M::construct(b,src,v)!=T::EXACT||v.radius_squared.limb[0]!=169||
 v.source.Q.numerator.limb[0]!=2||v.source.Q.denominator.limb[0]!=3||b.divisions()!=0)return 2;
 if(M::audit(b,src,v)!=T::EXACT)return 3;
 auto other=src;other.Q.negative=true;
 if(M::audit(b,other,v)!=T::MISMATCH)return 4;
 auto bad=v;bad.radius_squared.limb[0]=170;
 if(M::audit(b,src,bad)!=T::MISMATCH)return 5;
 S::Register x{},y{},q{},d{},r{};
 if(!M::read_block(v,F::X,0,x)||!M::read_block(v,F::Y,0,y)||
 !M::read_block(v,F::Q_NUMERATOR,0,q)||!M::read_block(v,F::Q_DENOMINATOR,0,d)||
 !M::read_block(v,F::RADIUS_SQUARED,0,r)||x.bits!=512||y.bits!=512||
 q.bits!=512||d.bits!=512||r.bits!=512||q.tag==d.tag||x.tag==y.tag)return 6;
 if(!M::check_block(v,F::Q_NUMERATOR,0,q)||M::check_block(v,F::Q_DENOMINATOR,0,q))return 7;
 q.limb[15]=1;q.digest=S::checksum(q);
 if(M::check_block(v,F::Q_NUMERATOR,0,q))return 8;
 if(M::read_block(v,F::X,1,x)||x.limb[0]!=3)return 9;
 auto zero=src;zero.Q.numerator={};
 if(M::construct(b,zero,v)!=T::EXACT||!R::zero(v.source.Q.numerator))return 10;
 zero.x={};zero.y={};zero.z={};
 if(M::construct(b,zero,v)!=T::SINGULAR||v.radius_squared.limb[0]!=169)return 11;
 other=src;other.Q.denominator={};
 if(M::construct(b,other,v)!=T::INVALID)return 12;
 using W=QL::MODEL<161>;W::SOURCE w{};W::LONGA wide{};
 w.q_supplied=true;w.y.magnitude.limb[0]=1;w.Q.numerator.limb[160]=1;
 C::BUDGET wb{};
 if(W::construct(wb,w,wide)!=T::EXACT||W::blocks(F::Q_NUMERATOR)!=11||
 W::blocks(F::RADIUS_SQUARED)!=21)return 13;
 if(!W::read_block(wide,F::Q_NUMERATOR,10,q)||q.bits!=512||q.limb[0]!=1||
 !W::check_block(wide,F::Q_NUMERATOR,10,q)||W::check_block(wide,F::Q_NUMERATOR,9,q))return 14;
 if(!W::read_block(wide,F::RADIUS_SQUARED,20,r)||r.bits!=512)return 15;
 for(auto limb:r.limb)if(limb)return 16;
 if(W::audit(wb,w,wide)!=T::EXACT)return 17;
 C::BUDGET exhausted{};
 for(unsigned i=0;i<4096;++i)if(exhausted.admit(C::OP::ADD)!=C::STEP::EXACT)return 18;
 if(W::construct(exhausted,w,wide)!=T::O_LIMIT||!exhausted.stopped()||
 wide.source.Q.numerator.limb[160]!=1)return 19;
 return QL::Q_ROLE_CONFIRMED||QL::NATIVE_QUALIFIED||!QL::RELEASE_HOLD?20:0;
}
