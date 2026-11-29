/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/molecule.hpp"
#include "../shared/physics_lab_geometry.hpp"
#include "../shared/toolong_q62_core.hpp"

// Independent finite-domain reference, including mixed PASS/FAIL/UNKNOWN.
static CULTURES::QUALITSUMS pole(unsigned n) {
    using M=CULTURES::MEASUREMENT;
    constexpr M states[]{M::UNKNOWN,M::PASS,M::FAIL};
    M v[5]{};
    for(auto& x:v){x=states[n%3u];n/=3u;}
    return {v[0],v[1],v[2],v[3],v[4]};
}
static bool exhaustive_haoda() {
    using namespace CULTURES;
    constexpr auto p=MEASUREMENT::PASS;
    constexpr QUALITSUMS good{p,p,p,p,p};
    for(unsigned i=0;i<243u;++i)for(unsigned j=0;j<243u;++j) {
        const QUALITY q{good,good,pole(i)};
        const EXPERIENCE e{pole(j)};
        const auto f=QAIE::CAST(q,e);
        const auto rev=EAIQ::ADJUST(q,e);
        bool fail=false,unknown=false;
        unsigned a=i,b=j;
        for(unsigned k=0;k<5u;++k) {
            const auto x=a%3u,y=b%3u;
            fail=fail||x==2u||y==2u;
            unknown=unknown||x==0u||y==0u;
            a/=3u;b/=3u;
        }
        const auto expected=fail?ALARM::CORRECTION_REQUIRED:unknown?ALARM::HOLD:ALARM::CALIBRATED;
        if(!CROSS_PRODUCT_MULTIPLY::VERIFY_TRANSPOSE(f,rev.REVERSE)||
           rev.STATUS!=expected||HAODA{q,e}.EVALUATE()!=expected)return false;
        for(unsigned k=0;k<5u;++k)for(unsigned m=0;m<5u;++m) {
            unsigned x=i,y=j;
            for(unsigned s=0;s<k;++s)x/=3u;
            for(unsigned s=0;s<m;++s)y/=3u;
            x%=3u;y%=3u;
            const auto cell=x==2u||y==2u?MEASUREMENT::FAIL:
                x==1u&&y==1u?MEASUREMENT::PASS:MEASUREMENT::UNKNOWN;
            if(f.CELL[k][m]!=cell)return false;
        }
    }
    return true;
}

int main() {
    using namespace CULTURES;
    using SWE::PHYSICS_LAB::UNITS::PARTICLE_ATOM_OBSERVED;
    constexpr auto p=MEASUREMENT::PASS;
    constexpr QUALITSUMS good{p,p,p,p,p};
    constexpr QUALITSUMS bad{p,p,p,MEASUREMENT::FAIL,p};
    constexpr QUALITSUMS unknown{p,p,p,p,MEASUREMENT::UNKNOWN};
    constexpr PARTICLE_ATOM_OBSERVED atom{{{good,good,good},{good}}};
    if(!atom.THEORETICAL||atom.PHYSICAL||atom.EVALUATE()!=ALARM::CALIBRATED)return 1;
    if(HAODA{{good,good,good},{bad}}.EVALUATE()!=ALARM::CORRECTION_REQUIRED)return 2;
    if(HAODA{{good,good,good},{unknown}}.EVALUATE()!=ALARM::HOLD)return 3;
    if(!CROSS_PRODUCT_INT::VERIFY()||!MOLECULE::MOLECULE_INT::VERIFY()||!FIN_GOUT_INT::VERIFY())return 4;
    if(!swe::toolong_q62::sigma_sigma_sigma())return 5;
    constexpr auto source=SWE::PHYSICS_LAB::INVERSESQUARELAW::LONG(4.0,2.0);
    constexpr auto returned=SWE::PHYSICS_LAB::INVERSESQUARELAW::SHORT(4.0,2.0);
    if(!source.valid||!returned.valid||!DEKATONAizereduxi::VERIFY(source.value,returned.value,1.0))return 6;
    if(!exhaustive_haoda())return 7;
    return 0;
}
