/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/INNOVATION.hpp"
namespace I=SWE::INNOVATION;
constexpr bool verify() {
    using B=I::BIAS;using S=I::STATE;using T=I::STATUS;
    I::MODEL m{{B::flat,S::inferred},{B::orb,S::inferred},{0,0,0,0,false}};
    if(I::RECONCILE(m).status!=T::provisional||
       I::RECONCILE(m).bias!=B::unknown) return false;
    m.loss={0,0,1,1,true};
    if(I::RECONCILE(m).bias!=B::balanced||
       I::RECONCILE(m).status!=T::measured) return false;
    m.loss.flat=~0ULL;
    if(I::RECONCILE(m).bias!=B::orb) return false;
    m.loss.orb=~0ULL;m.loss.flat=0;
    if(I::RECONCILE(m).bias!=B::flat) return false;
    m.loss.source_id=0;
    if(I::RECONCILE(m).status!=T::hold) return false;
    m.loss.available=false;m.presentation={B::unknown,S::unknown};
    if(I::RECONCILE(m).status!=T::hold) return false;
    m.presentation={B::flat,S::unknown};
    return I::RECONCILE(m).status==T::hold;
}
static_assert(verify());
int main(){return verify()?0:1;}
