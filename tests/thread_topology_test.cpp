// SPDX-License-Identifier: 0BSD
#include "../shared/THREAD_TOPOLOGY.hpp"
using namespace SWE::THREAD_TOPOLOGY;
constexpr TOPOLOGY complete() noexcept {
    TOPOLOGY t{};
    for(unsigned i=0;i<VISTA;++i) {
        auto v=THEADER::route(i);
        t.cell[v.domain][v.operation][v.observation]={1ULL,i+1ULL,STATE::PASS};
    }
    return t;
}
bool negative() noexcept {
    auto t=complete();
    if(t.RX(0)!=RX_STATE::RECONCILED || t.RX(193)!=RX_STATE::NEW_IMPORT) return false;
    for(unsigned i=0;i<VISTA;++i) {
        auto v=THEADER::route(i);
        auto& w=t.cell[v.domain][v.operation][v.observation];
        const auto saved=w;
        w.state=STATE::UNKNOWN;
        if(t.RX(0)!=RX_STATE::HOLD) return false;
        w.state=STATE::FAIL;
        if(t.RX(0)!=RX_STATE::CONFLICT) return false;
        w=saved; w.receipt=0;
        if(t.RX(0)!=RX_STATE::HOLD) return false;
        w=saved; w.source=0;
        if(t.RX(0)!=RX_STATE::HOLD) return false;
        w=saved;
    }
    return true;
}
static_assert(complete().RX(0)==RX_STATE::RECONCILED);
int main() { return verify_routes() && negative()?0:1; }
