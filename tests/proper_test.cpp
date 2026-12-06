// SPDX-License-Identifier: 0BSD
#include "../shared/proper.hpp"
using namespace SWE::SDLC_LAB;
constexpr bool regression() {
    for(unsigned i=0;i<9;++i) {
        if(CASTING::ROTATE(i,9)!=i || CASTING::REFLECT(CASTING::REFLECT(i))!=i) return false;
        for(unsigned n=0;n<=9;++n)
            if(!GOTEMZ::VERIFY({SPECTRUM_ANALYSIS::RAINBOW[i].R,n,9},GOTEMZ::MODEL)) return false;
    }
    if(GOTEMZ::VERIFY({255,1,0},GOTEMZ::MODEL)) return false;
    if(GOTEMZ::VERIFY({255,3,5},[](GOTEMZ::Input) noexcept {return GOTEMZ::Output{764,5};})) return false;
    return !PROPER{}.candidate() && PYRAMID_EYE{}.missing()==31;
}
static_assert(regression());
int main() { return regression()?0:1; }
