/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_FOIL_R04.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace F=GLONASS::BIOFIZZ::SOLDAT_FOIL_R04;
constexpr bool fixture(){
 F::Witness w{};if(!F::build(w)||!F::audit(w))return false;
 if(F::binary_cells(1)!=2||F::binary_cells(2)!=4||F::binary_cells(3)!=8||F::binary_cells(4)!=16)return false;
 if(w.foil.word[1].left!=0||w.foil.word[1].right!=1||w.foil.word[3].left!=1||w.foil.word[3].right!=0)return false;
 if(w.state[47].division.quotient!=5||w.state[47].division.remainder!=7||!F::positive(w.state[7]))return false;
 auto bad=w;bad.foil.residual[3][0]=1;if(F::audit(bad))return false;
 bad=w;bad.state[47]=bad.state[7];if(F::audit(bad))return false;
 bad=w;bad.state[47].division.step[1].remainder=0;return !F::audit(bad);
}
static_assert(fixture());
int main(){return fixture()?0:1;}
