// SPDX-License-Identifier: 0BSD
#include "../shared/RULIEJEWELIE.hpp"
namespace J=GLONASS::RULIEJEWELIE;
constexpr bool witness() {
    constexpr J::D::NODE a{6000000,50000000,1,800,0,1,1,101,J::D::EVIDENCE::PROPOSED,1,true};
    constexpr J::D::NODE b{103000000,47000000,1,1200,0,2,2,102,J::D::EVIDENCE::PROPOSED,9,true};
    const auto jewel=J::make(a,b);
    J::R::HALVES h{};
    if(!J::recover(jewel,h)||J::make(a,a).valid)return false;
    const auto x=J::D::channels(a),y=J::D::channels(b);
    for(unsigned i=0;i<9;++i)
        if(h.jewel.axis[i]!=x.axis[i]||h.longa.axis[i]!=y.axis[i])return false;
    for(unsigned d=0,count=1;d<=5;++d,count*=4) {
        for(unsigned k=0;k<count;++k) {
            const auto c=J::quarter(-3,8,d,k);
            if(!c.valid||c.denominator!=count||c.low!=-3LL*count+11LL*k||
               c.high!=c.low+11)return false;
            if(k+1<count&&c.high!=J::quarter(-3,8,d,k+1).low)return false;
        }
    }
    const auto edge=J::quarter(-J::R::LIMIT,J::R::LIMIT,14,268435455);
    if(!edge.valid||edge.high!=J::R::LIMIT*edge.denominator||
       edge.high-edge.low!=2*J::R::LIMIT)return false;
    if(J::quarter(1,0,0,0).valid||J::quarter(0,1,15,0).valid||
       J::quarter(0,1,1,4).valid)return false;
    for(unsigned i=1;i<=10;++i) {
        const auto c=J::station_color(i);
        if(!c.valid||!c.denominator||c.r>255*c.denominator||
           c.g>255*c.denominator||c.b>255*c.denominator)return false;
    }
    const auto red=J::rainbow(0,7),violet=J::rainbow(6,7);
    if(red.r!=255*red.denominator||red.g||red.b||
       violet.r!=148*violet.denominator||violet.g||violet.b!=211*violet.denominator)return false;
    return !J::station_color(0).valid&&!J::station_color(11).valid&&!J::rainbow(0,1).valid;
}
static_assert(witness());
int main(){return witness()?0:1;}
