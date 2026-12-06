// SPDX-License-Identifier: 0BSD
#include "../shared/HUALAO_ACCESSIBILITY.hpp"
namespace H=HUALAO_ACCESSIBILITY;
constexpr H::STREAM fixture(unsigned code) noexcept {
    H::STREAM s{};
    for(unsigned i=0;i<H::COUNT;++i) {
        s.hints[i]={static_cast<H::HINT>(i),static_cast<H::STATE>(code%3),i+1ULL};
        code/=3;
    }
    return s;
}
constexpr bool check(unsigned code) noexcept {
    const auto s=fixture(code);
    const auto w=H::COREAOING(s);
    return w.forward.valid&&w.backward.valid&&w.shell==0&&
        (w.forward.passed|w.forward.failed|w.forward.unknown)==H::FULL&&
        !(w.forward.passed&w.forward.failed)&&
        !(w.forward.passed&w.forward.unknown)&&
        !(w.forward.failed&w.forward.unknown)&&
        w.ready==(code==3280);
}
constexpr bool malformed() noexcept {
    auto s=fixture(3280);
    s.hints[0].provenance=0;
    if(H::COREAOING(s).ready)return false;
    s=fixture(3280);s.hints[0].id=s.hints[1].id;
    if(H::COREAOING(s).ready)return false;
    s=fixture(3280);s.hints[0].id=H::HINT::COUNT;
    if(H::COREAOING(s).ready)return false;
    s=fixture(3280);s.hints[0].state=static_cast<H::STATE>(255);
    return !H::COREAOING(s).ready;
}
static_assert(check(0)&&check(3280)&&check(6560)&&malformed());
int main(){
    for(unsigned i=0;i<6561;++i)if(!check(i))return 1;
    return malformed()?0:1;
}
