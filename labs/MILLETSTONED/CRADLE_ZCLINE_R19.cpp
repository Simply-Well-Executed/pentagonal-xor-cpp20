/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_ZCLINE_BRIDGE_R19.hpp"
namespace Z=SWE::DONBASS::BUF33::ZCLINE_R19;
int main(){
 if(!Z::valid(Z::ROUTE))return 1;
 if(!Z::negative_fixture())return 2;
 if(Z::P::partner(3)!=3||Z::P::partner(9)!=9||
    Z::other_anchor(3)!=9||Z::other_anchor(9)!=3||
    Z::other_anchor(1)!=0)return 3;
 if(!Z::same(Z::mirror(Z::ROUTE.mirrored),Z::ROUTE.first))return 4;
 if(Z::NATIVE_QUALIFIED||!Z::RELEASE_HOLD)return 5;
 return 0;
}
