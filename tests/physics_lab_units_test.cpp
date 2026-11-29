/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/molecule.hpp"
#include "../shared/physics_lab_geometry.hpp"
#include "../shared/toolong_q62_core.hpp"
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
    return 0;
}
