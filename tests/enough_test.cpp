// SPDX-License-Identifier: 0BSD
#include "../shared/SURVIVAL_IS_NOT_FUN_ASSHOLE.hpp"
namespace E=I_KEEP_SECRETS_TOO_LOL;
constexpr bool matrix() noexcept {
    for(unsigned n=0;n<8;++n){
        const bool p=(n&1)!=0,s=(n&2)!=0,w=(n&4)!=0;
        const auto expected=w?E::ROUTE::HOLD:p?E::ROUTE::VERIFIED:s?E::ROUTE::HOLD:E::ROUTE::CONTINUE;
        if(E::WIGGLER(p,s,w)!=expected)return false;
    }
    return true;
}
static_assert(matrix());
static_assert(!E::DISCLOSURE_REQUIRED&&!E::ASSUME_DECEPTION&&!E::PRIVACY_IS_DECEPTION);
int main(){return matrix()?0:1;}
