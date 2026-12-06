// SPDX-License-Identifier: 0BSD
#include "../shared/STARS.hpp"
namespace {
using namespace SWE::stars;
constexpr INPUT fixture(unsigned mask) noexcept {
    INPUT i{};i.revision_id=1;i.protocol_id=2;
    for(unsigned j=0;j<5;++j)i.pentagon.vertex[j]={j+1,1,2,
        mask&(1u<<j)?A::STATUS::PASS:A::STATUS::HOLD};
    i.league_review={6,1,2,mask&32u?A::STATUS::PASS:A::STATUS::HOLD};
    i.nuance_review={7,1,2,mask&64u?A::STATUS::PASS:A::STATUS::HOLD};
    return i;
}
constexpr bool all() noexcept {
    for(unsigned m=0;m<128;++m) {
        unsigned c=0;for(unsigned j=0;j<7;++j)c+=(m>>j)&1u;
        const auto r=REFLECT(fixture(m));
        if(r.xor7!=bool(c%2)||r.unresolved!=7-c||
           (r.status==A::STATUS::PASS)!=(m==127))return false;
    }
    return true;
}
static_assert(all());
static_assert(REFLECT(fixture(127)).axom.parity&&!REFLECT(fixture(127)).xor6&&REFLECT(fixture(127)).xor7);
static_assert(REFLECT(fixture(1)).xor7&&REFLECT(fixture(1)).status==A::STATUS::HOLD);
constexpr bool reject() noexcept {
    auto i=fixture(127);i.nuance_review.evidence_id=6;
    if(REFLECT(i).status!=A::STATUS::HOLD)return false;
    i=fixture(127);i.league_review.protocol_id=9;
    if(REFLECT(i).status!=A::STATUS::HOLD)return false;
    i=fixture(127);i.pentagon.vertex[4].evidence_id=1;
    if(REFLECT(i).status!=A::STATUS::HOLD)return false;
    i=fixture(127);i.nuance_review.status=A::STATUS::CONFLICT;
    return REFLECT(i).status==A::STATUS::CONFLICT;
}
static_assert(reject());
static_assert(VALID_MAP()&&!RELEASE_AUTHORIZED&&!A::CLINICAL_DIAGNOSIS_AUTHORIZED);
}
int main(){return 0;}
