// SPDX-License-Identifier: 0BSD
#pragma once
#include "STARYA.hpp"
#include "KUNTING.hpp"

namespace SWE::psychoanalysis {
using U=SWE::neat::U;
enum class STATUS : unsigned char { HOLD, PASS, CONFLICT };
enum class FACULTY : unsigned char { STANDARDIZATION, NEAT, TIDY, SCAFFOLD, KUNTING };
struct RECEIPT {
    U evidence_id, revision_id, protocol_id;
    STATUS status;
};
struct PENTAGON { RECEIPT vertex[5]; };
struct PSYCHOANALYSIS {
    PENTAGON source;
    bool parity;
    unsigned unresolved;
    STATUS status;
};
using AXOM=PSYCHOANALYSIS;
constexpr bool ACTIVE(RECEIPT r,U revision,U protocol) noexcept {
    return r.evidence_id&&revision&&protocol&&r.revision_id==revision&&
           r.protocol_id==protocol&&r.status==STATUS::PASS;
}
constexpr AXOM REFLECT(PENTAGON p,U revision,U protocol) noexcept {
    swe::starya::PENTAGON bits{};
    unsigned unresolved=0;bool conflict=false;
    for(unsigned i=0;i<5;++i) {
        const auto r=p.vertex[i];
        bool unique=true;
        for(unsigned j=0;j<i;++j)
            if(r.evidence_id==p.vertex[j].evidence_id)unique=false;
        bits.bit[i]=unique&&ACTIVE(r,revision,protocol);
        if(!bits.bit[i])++unresolved;
        if(r.status==STATUS::CONFLICT)conflict=true;
    }
    return {p,swe::starya::PENTAGONAL_XOR(bits),unresolved,
        conflict?STATUS::CONFLICT:unresolved?STATUS::HOLD:STATUS::PASS};
}
inline constexpr bool CLINICAL_DIAGNOSIS_AUTHORIZED=false;
}
