// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::THREAD_TOPOLOGY {
inline constexpr unsigned NINE=9, VISTA=NINE*NINE*NINE;
enum class STATE : unsigned char { UNKNOWN, PASS, FAIL };
enum class RX_STATE : unsigned char { HOLD, CONFLICT, NEW_IMPORT, RECONCILED };
enum class DOMAIN : unsigned char { ANCESTRY, CONTENT, DEPENDENCY, PROVENANCE, ROUTE, THREAD, SCHEDULE, QUALIFICATION, RECOVERY };
enum class OPERATION : unsigned char { DISCOVER, IDENTIFY, BIND, ROUTE, SCHEDULE, EXECUTE, VALIDATE, INTEGRATE, SEAL };
struct VECTOR { unsigned domain{}, operation{}, observation{}; bool valid{}; };
constexpr bool same(VECTOR a,VECTOR b) noexcept {
    return a.valid && b.valid && a.domain==b.domain &&
           a.operation==b.operation && a.observation==b.observation;
}
struct THEADER {
    static constexpr VECTOR route(unsigned i) noexcept {
        if(i>=VISTA) return {};
        return {i/81U,(i/9U)%9U,i%9U,true};
    }
};
struct DESCHEDULER {
    static constexpr VECTOR route(unsigned i) noexcept {
        if(i>=VISTA) return {};
        return THEADER::route(VISTA-1U-i);
    }
};
// Opaque local identifiers, not authenticated receipts or hashes.
struct WITNESS { unsigned long long source{}, receipt{}; STATE state{STATE::UNKNOWN}; };
struct TOPOLOGY {
    WITNESS cell[NINE][NINE][NINE]{};
    constexpr STATE evaluate() const noexcept {
        bool incomplete=false;
        for(unsigned i=0;i<VISTA;++i) {
            auto v=THEADER::route(i);
            const auto& w=cell[v.domain][v.operation][v.observation];
            if(w.state==STATE::FAIL) return STATE::FAIL;
            if(w.state!=STATE::PASS || !w.source || !w.receipt) incomplete=true;
        }
        return incomplete?STATE::UNKNOWN:STATE::PASS;
    }
    constexpr RX_STATE RX(unsigned long long incoming) const noexcept {
        const auto s=evaluate();
        if(s==STATE::FAIL) return RX_STATE::CONFLICT;
        if(s!=STATE::PASS) return RX_STATE::HOLD;
        return incoming?RX_STATE::NEW_IMPORT:RX_STATE::RECONCILED;
    }
};
// Reverse traversal is not an inverse of Git merge or actual execution.
constexpr bool verify_routes() noexcept {
    bool seen[VISTA]{};
    for(unsigned i=0;i<VISTA;++i) {
        auto a=THEADER::route(i);
        if(!a.valid || a.domain>=NINE || a.operation>=NINE || a.observation>=NINE) return false;
        const unsigned k=a.domain*81U+a.operation*9U+a.observation;
        if(seen[k] || !same(a,DESCHEDULER::route(VISTA-1U-i))) return false;
        seen[k]=true;
    }
    return !THEADER::route(VISTA).valid && !DESCHEDULER::route(VISTA).valid &&
           !THEADER::route(~0U).valid && !DESCHEDULER::route(~0U).valid;
}
static_assert(VISTA==729U);
static_assert(verify_routes());
static_assert(TOPOLOGY{}.RX(0)==RX_STATE::HOLD);
}
