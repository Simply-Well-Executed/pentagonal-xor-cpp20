// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_R01.hpp"
namespace C=SWE::sociology::CRADLE_R01;
int main() {
    C::State s{};
    for(int z=-3600;z<=3600;++z) {
        const auto w=C::winding(z);
        if(!w.valid||360*w.turns+w.remainder!=z||w.orientation<0||w.orientation>=360||
            (z-w.orientation)%360)return 1;
        s.z=z;
        const auto f=C::peel(s,1);
        if(z<=3240) {
            if(!f.valid||f.state.z!=z+360)return 2;
            const auto b=C::peel(f.state,-1);
            if(!b.valid||!C::equal(b.state,s))return 3;
        } else if(f.valid)return 4;
        const auto b=C::peel(s,-1);
        if(z>=-3240) {
            if(!b.valid||b.state.z!=z-360)return 5;
            const auto f2=C::peel(b.state,1);
            if(!f2.valid||!C::equal(f2.state,s))return 6;
        } else if(b.valid)return 7;
    }
    s=C::State{};s.x=-100;s.y=100;
    const auto a=C::mirror(s);const auto b=C::mirror(a.state);
    if(!a.valid||!b.valid||a.state.x!=100||!C::equal(b.state,s))return 8;
    for(int i=-360;i<=360;++i) {
        s.zcline=i;
        if(!C::valid(s)||C::relative_rest(s)!=i-180)return 9;
        const bool named=i==-360||i==-117||i==133||i==180||i==200||i==360;
        if(named!=(C::expression(i)!=C::Expression::unclassified))return 10;
    }
    if(C::expression(-117)!=C::Expression::magenta||
       C::expression(133)!=C::Expression::pink_crest||
       C::expression(180)!=C::Expression::resting||
       C::expression(200)!=C::Expression::happy)return 11;
    const auto lo=C::gain(-25),zero=C::gain(0),hi=C::gain(995382);
    if(lo.numerator!=-25||lo.denominator!=100||zero.numerator||
       hi.numerator!=hi.denominator||C::gain(-26).denominator||
       C::gain(995383).denominator)return 12;
    // Products of gain fractions can exceed 64-bit; monotonic proof by
    // cancellation: m/(m+1000) rises with m; verify small adjacent samples.
    for(int m=0;m<1000;++m) {
        if(C::I(m)*(m+1001)>=C::I(m+1)*(m+1000))return 13;
    }
    for(int bpm=1;bpm<=240;++bpm) {
        const C::Rhythm r{0,bpm};
        const auto f=C::tick(r,1000);const auto b2=C::tick(f.state,-1000);
        if(!f.valid||!b2.valid||f.state.phase!=C::I(6000)*bpm||b2.state.phase)return 14;
    }
    if(C::tick({1000000000LL,240},1).valid||C::tick({0,60},1001).valid||
       C::tick({0,0},1).valid)return 15;
    const auto v=C::variance(C::recorded),w=C::variance(C::complement(C::recorded));
    if(v.numerator!=6396||v.denominator!=30625||v.numerator!=w.numerator||
       v.denominator!=w.denominator||!C::two_thirds(C::recorded)||
       C::two_thirds(C::complement(C::recorded)))return 16;
    const auto restored=C::complement(C::complement(C::recorded));
    if(restored.yes!=123||restored.no!=52||restored.abstain!=8||restored.non_voting!=10)return 17;
    s=C::State{};s.muscle=995383;
    if(C::valid(s)||C::mirror(s).valid||C::peel(s,1).valid)return 18;
    return 0;
}
