/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/tree_pli_worker.hpp"
namespace A=AUTOMATION::TREE_PLI;
constexpr A::OID oid(char c) {
    A::OID o{};
    for(unsigned i=0;i<40;++i)o.text[i]=c;
    return o;
}
constexpr bool verify() {
    using E=A::EVIDENCE;using D=A::DECISION;
    A::VARIABLES v{oid('1'),oid('2'),oid('3'),oid('4'),0,2,true,false,true,
        E::qualified,E::qualified,E::qualified,E::qualified,E::qualified};
    auto p=A::WORKER::QUALIFICATION_TESTING(v);
    if(p.decision!=D::prune_review||!(p.source.root==v.root)||!(p.source.leaf==v.leaf))return false;
    v.regression=E::missing;
    if(A::WORKER::QUALIFICATION_TESTING(v).decision!=D::reconcile)return false;
    v.snapshot_stable=false;
    if(A::WORKER::QUALIFICATION_TESTING(v).decision!=D::hold)return false;
    v.snapshot_stable=true;v.ahead=1;
    if(A::WORKER::QUALIFICATION_TESTING(v).decision!=D::hold)return false;
    v.ancestor=false;v.leaf={};
    return A::WORKER::QUALIFICATION_TESTING(v).decision==D::reconcile;
}
static_assert(verify());
int main(){return verify()?0:1;}
