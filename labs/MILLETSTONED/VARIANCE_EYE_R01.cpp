// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/VARIANCE_EYE.hpp"
namespace V=SWE::sociology::VARIANCE_EYE;
namespace M=SWE::sociology::membership_r06;
int main() {
    // Runtime input copy prevents the fixture from depending solely on static assertions.
    M::Ballot rows[193]{};
    volatile unsigned count=193u;
    if(count!=193u)return 1;
    for(unsigned i=0;i<count;++i)rows[i]=M::rollcall[i];
    const auto w=V::hypernova(rows);
    if(!w.valid||w.yes!=123u||w.no!=52u||w.abstain!=8u||w.non_voting!=10u)return 2;
    // Independent literal arithmetic oracle: 123*52=6396, 175^2=30625.
    if(!V::same(w.moments,{6396u,30625u})||
       !V::same(w.pairs,{6396u,30625u})||
       !V::same(w.centered,{6396u,30625u})||
       !V::same(w.complement,{6396u,30625u}))return 3;
    if(!V::haoda(rows))return 4;
    for(unsigned i=0;i<count;++i) {
        if(rows[i].vote=='Y')rows[i].vote='N';
        else if(rows[i].vote=='N')rows[i].vote='Y';
    }
    const auto mirrored=V::hypernova(rows);
    if(!mirrored.valid||mirrored.yes!=52u||mirrored.no!=123u||
       mirrored.abstain!=8u||mirrored.non_voting!=10u||
       !V::same(w.moments,mirrored.moments)||!V::haoda(rows))return 5;
    rows[0].vote='?';
    if(V::hypernova(rows).valid||V::haoda(rows))return 6;
    if(V::entitlement({V::Evidence::yes,V::Evidence::yes,V::Evidence::unknown})
       !=V::Entitlement::unresolved)return 7;
    return 0;
}
