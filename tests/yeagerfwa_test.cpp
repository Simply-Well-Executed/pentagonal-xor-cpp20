/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/YEAGERFWA.hpp"
namespace O=YEAGERFWA::OPM;
constexpr bool test() {
    unsigned admitted=0, rejected=0;
    unsigned visible[256]{};
    for(unsigned i=0;i<256;++i) {
        const auto w=O::OBSERVE(i);
        if(!w.valid || w.source_id!=i)return false;
        unsigned reconstructed=0;
        for(unsigned p:w.position)reconstructed=reconstructed*4+p;
        if(reconstructed!=i)return false;
        if(O::CLIPPING(w)){++admitted;++visible[O::VISIBLE_KEY(w)];}
        else ++rejected;
    }
    unsigned unique=0;
    for(unsigned n:visible) {
        if(n){if(n!=2)return false;++unique;}
    }
    auto forged=O::OBSERVE(27);
    forged.position[0]=3;
    return admitted==24 && rejected==232 && unique==12 &&
        !O::CLIPPING(forged) && O::COREAOING().reconciled;
}
static_assert(test());
int main(){return test()?0:1;}
