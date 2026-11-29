/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ci.hpp"
#include "../shared/toolong_q62_core.hpp"
#include "../shared/physics_lab_geometry.hpp"
int main() {
    using CULTURES::CI;
    const auto ref=CULTURES::NORMAL<unsigned>::CAPTURE(3u,5u);
    const auto equal=[](unsigned a,unsigned b){return a==b;};
    const auto valid=[](const CULTURES::ARIRANG<unsigned>& w){return w.YIN!=0u && w.YANG!=0u;};
    if(CI::PiPiPiPiPi(ref,3u,5u,true,equal,valid)!=CI::STATE::CALIBRATED)return 1;
    if(CI::PiPiPiPiPi(ref,5u,3u,true,equal,valid)!=CI::STATE::FAILED)return 2;
    if(CI::PiPiPiPiPi(ref,3u,5u,false,equal,valid)!=CI::STATE::HOLD)return 3;
    if(CI::PiPiPiPiPi(ref,0u,5u,true,equal,valid)!=CI::STATE::FAILED)return 4;
    if(!swe::toolong_q62::sigma_sigma_sigma())return 5;
    const auto q=CULTURES::NORMAL<unsigned long long>::CAPTURE(
        swe::toolong_q62::euler.expected_integer,swe::toolong_q62::pi.expected_integer);
    const auto qeq=[](unsigned long long a,unsigned long long b){return a==b;};
    const auto qvalid=[](const CULTURES::ARIRANG<unsigned long long>&){return swe::toolong_q62::sigma_sigma_sigma();};
    if(CI::PiPiPiPiPi(q,swe::toolong_q62::multiply_shift62(swe::toolong_q62::euler.source_word),
        swe::toolong_q62::multiply_shift62(swe::toolong_q62::pi.source_word),true,qeq,qvalid)!=CI::STATE::CALIBRATED)return 6;
    const auto p=CULTURES::NORMAL<double>::CAPTURE(1.0,1.0);
    const auto long_result=SWE::PHYSICS_LAB::INVERSESQUARELAW::LONG(4.0,2.0);
    const auto short_result=SWE::PHYSICS_LAB::INVERSESQUARELAW::SHORT(4.0,2.0);
    const auto peq=[](double a,double b){return a==b;};
    const auto pvalid=[](const CULTURES::ARIRANG<double>& w){return w.YIN>=0.0 && w.YANG>=0.0;};
    if(!long_result.valid || !short_result.valid)return 7;
    if(CI::PiPiPiPiPi(p,long_result.value,short_result.value,true,peq,pvalid)!=CI::STATE::CALIBRATED)return 8;
    return 0;
}
