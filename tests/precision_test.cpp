/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/WHOLE.hpp"
#include "../shared/XAND.hpp"
#include "../shared/XAND_AIRGAP.hpp"
#include "../shared/NULLoperandTERMINATEwithNOP.hpp"
#include "../shared/FAIR_ENOUGH_WHOLE.hpp"
#include "../shared/HARMONOUS.hpp"
int main() {
 namespace W=::SWE::WHOLE;
 namespace X=::SWE::XAND;
 namespace A=X::AIRGAP;
 namespace N=X::SHORT_CIRCUIT;
 unsigned calls=0;
 const auto r=N::NULLoperandTERMINATEwithNOP(N::OP::OR,{A::STATE::READY,true},[&](){++calls;return A::RESULT{A::STATE::HOLD,false};});
 if(calls||r.tail!=N::TAIL::NOP||!r.result.value||r.result.state!=A::STATE::READY)return 1;
 if(W::QUALIFY({1,0,0})||!W::QUALIFY({1,1,1}))return 2;
 if(!X::VERIFY()||!N::VERIFY())return 3;
 if(A::RESOLVE({A::KIND::SAMPLE,true,7},{}).state!=A::STATE::HOLD)return 4;
 return 0;
}
