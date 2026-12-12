// SPDX-License-Identifier: 0BSD
#include "../shared/CHRISTINEDLONGA.hpp"
namespace C=GLONASS::CHRISTINEDLONGA;
constexpr bool witness() {
    for(unsigned d=0,n=1;d<=5;++d,n*=4) {
        for(unsigned i=0;i<n;++i) {
            auto cell=C::J::quarter(-3,8,d,i);
            const auto m=C::measure(-3,8,d,i,cell);
            if(m.status!=C::STATUS::QUARTILED||m.residual_low||m.residual_high||m.scale!=n)return false;
        }
    }
    C::J::CELL cells[4]{};
    for(unsigned i=0;i<4;++i)cells[i]=C::J::quarter(-3,8,1,i);
    if(C::measure_four(-3,8,cells)!=C::STATUS::QUARTILED)return false;
    ++cells[1].high;
    const auto bad=C::measure(-3,8,1,1,cells[1]);
    if(bad.status!=C::STATUS::OFF_GRID||bad.residual_low||bad.residual_high!=1||
       C::measure_four(-3,8,cells)!=C::STATUS::OFF_GRID)return false;
    cells[1]=C::J::quarter(-3,8,1,1);
    cells[1].denominator=3;
    if(C::measure_four(-3,8,cells)!=C::STATUS::INVALID)return false;
    if(C::measure(3,3,1,0,C::J::quarter(3,3,1,0)).status!=C::STATUS::DEGENERATE||
       C::measure(1,0,0,0,{}).status!=C::STATUS::INVALID||
       C::measure(0,1,15,0,{}).status!=C::STATUS::INVALID)return false;
    const auto limit=C::J::quarter(-C::R::LIMIT,C::R::LIMIT,14,268435455);
    if(C::measure(-C::R::LIMIT,C::R::LIMIT,14,268435455,limit).status!=C::STATUS::QUARTILED)return false;
    constexpr C::J::D::NODE a{6000000,50000000,1,800,0,1,1,101,C::J::D::EVIDENCE::PROPOSED,1,true};
    constexpr C::J::D::NODE b{103000000,47000000,1,1200,0,2,2,102,C::J::D::EVIDENCE::PROPOSED,9,true};
    const auto j=C::J::make(a,b), invalid=C::J::make(a,a);
    const auto c=C::convert(j);
    if(!c.valid||c.source_id!=2||C::convert(invalid).valid)return false;
    const auto expected=C::J::D::channels(b);
    for(unsigned i=0;i<9;++i)if(c.longa.axis[i]!=expected.axis[i])return false;
    if(c.differential.source[0]!=1||c.differential.source[1]!=0||
       c.differential.negative[0]||!c.differential.negative[1])return false;
    qaeaser::fold inv{};
    if(!qaeaser::inverse(c.differential,inv))return false;
    for(unsigned bits=0;bits<4;++bits)for(unsigned n=0;n<32;++n) {
        const qaeaser::state input{{{n,(n+7)%32,0,0,0}},bits};
        qaeaser::state folded{},back{};
        if(!qaeaser::apply(c.differential,input,folded)||!qaeaser::apply(inv,folded,back)||
           back.bits!=bits)return false;
        for(unsigned i=0;i<5;++i)if(back.phase.numerator[i]!=input.phase.numerator[i])return false;
    }
    return true;
}
static_assert(witness());
int main(){return witness()?0:1;}
