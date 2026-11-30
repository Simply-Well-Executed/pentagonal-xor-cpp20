/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace AUTOMATION::TREE_PLI {
using U64=unsigned long long;
enum class EVIDENCE : unsigned char { missing, observed, qualified };
enum class DECISION : unsigned char { hold, reconcile, prune_review };
struct OID final {
    char text[65]{};
    constexpr bool valid() const noexcept {
        unsigned n=0;
        while(n<65 && text[n]) {
            const char c=text[n++];
            if(!((c>='0'&&c<='9')||(c>='a'&&c<='f'))) return false;
        }
        return n==40 || n==64;
    }
    constexpr bool operator==(const OID&) const = default;
};
// Four coordinate identities; a candidate leaf is optional until actually built.
struct VARIABLES final {
    OID root, branch, trunk, leaf;
    U64 ahead, behind;
    bool ancestor, tree_equal, snapshot_stable;
    EVIDENCE exchange, topology, rights, regression, external_refs;
};
// Three stages, retaining all four OIDs in the projection.
struct WORKER final {
    struct PROJECTION final {
        VARIABLES source;
        bool inventory, reconciliation, qualification;
        DECISION decision;
    };
    static constexpr PROJECTION QUALIFICATION_TESTING(const VARIABLES& v) noexcept {
        const bool inventory=v.root.valid()&&v.branch.valid()&&v.trunk.valid()&&
            v.snapshot_stable&&(v.ancestor==(v.ahead==0));
        const bool reconciliation=inventory&&v.leaf.valid()&&
            v.exchange==EVIDENCE::qualified&&v.topology==EVIDENCE::qualified;
        const bool qualification=reconciliation&&v.rights==EVIDENCE::qualified&&
            v.regression==EVIDENCE::qualified&&v.external_refs==EVIDENCE::qualified;
        const auto d=!inventory?DECISION::hold:
            qualification?DECISION::prune_review:
            DECISION::reconcile;
        return {v,inventory,reconciliation,qualification,d};
    }
    struct ORG final { using INPUT=VARIABLES; };
    struct IMP final {
        static constexpr PROJECTION RUN(const VARIABLES& v) noexcept {return QUALIFICATION_TESTING(v);}
    };
    struct INT final {
        static constexpr bool VERIFY() noexcept {
            const auto p=IMP::RUN({});
            return p.decision==DECISION::hold&&!p.inventory&&!p.qualification;
        }
    };
    using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
};
static_assert(WORKER::CONTRACT::VERIFY());
}
