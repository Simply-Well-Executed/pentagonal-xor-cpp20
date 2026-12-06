// SPDX-License-Identifier: 0BSD
#include "../shared/SCAFFOLD.hpp"
namespace {
using namespace SWE::scaffold;
static_assert(COUNT==31&&ACYCLIC());
static_assert(CLOSURE(TOPIC::PURPOSE)==0);
static_assert(CLOSURE(TOPIC::PAIRED_T)&BIT(TOPIC::RELATED));
static_assert(!(CLOSURE(TOPIC::PAIRED_T)&BIT(TOPIC::UNRELATED)));
static_assert(CLOSURE(TOPIC::LOGISTIC)&BIT(TOPIC::GENERAL_LINEAR));
static_assert(CLOSURE(TOPIC::ESTIMATION)&BIT(TOPIC::EXPERIMENTAL_DESIGN));
constexpr MODULE fixture() noexcept {
    MODULE m{};
    m.topic=TOPIC::PAIRED_T;m.claim_id=20;m.revision_id=1;m.protocol_id=2;
    m.cornerstone={{N::CHECK::PASS,11},{N::CHECK::PASS,12},{N::CHECK::PASS,13}};
    m.evidence={{{1,10,20,31,N::SOURCE_KIND::ORIGINAL_RESEARCH,N::FINDING::SUPPORTS,true,true},
      {2,10,20,32,N::SOURCE_KIND::ENCYCLOPEDIA,N::FINDING::SUPPORTS,true,true},
      {3,11,20,33,N::SOURCE_KIND::TECHNICAL_GUIDE,N::FINDING::LIMITS,true,true},
      {4,12,20,34,N::SOURCE_KIND::TECHNICAL_GUIDE,N::FINDING::SUPPORTS,true,true}}};
    m.practice={N::CHECK::PASS,41};m.methodology_review={N::CHECK::PASS,42};
    return m;
}
constexpr bool gates() noexcept {
    auto m=fixture();const auto deps=CLOSURE(m.topic);
    if(REVIEW(m,0).status!=STATUS::HOLD)return false;
    if(REVIEW(m,deps).status!=STATUS::SUPPORTED_PRACTICE)return false;
    if(MAY_FADE(REVIEW(m,deps),true))return false;
    m.independent_demonstration={N::CHECK::PASS,43};
    if(!MAY_FADE(REVIEW(m,deps),true)||MAY_FADE(REVIEW(m,deps),false))return false;
    m.cornerstone.interface_contract=m.cornerstone.load_path;
    if(REVIEW(m,deps).status!=STATUS::HOLD)return false;
    m=fixture();m.evidence.lane[3].finding=N::FINDING::CONTRADICTS;
    if(REVIEW(m,deps).status!=STATUS::CONFLICT)return false;
    m=fixture();m.evidence.lane[3].claim_id=21;
    if(REVIEW(m,deps).status!=STATUS::HOLD)return false;
    m=fixture();m.evidence.lane[3].id=1;
    return REVIEW(m,deps).status==STATUS::HOLD;
}
static_assert(gates());
static_assert(!STATISTICAL_RELEASE_AUTHORIZED&&!PHYSICAL_SCAFFOLD_CERTIFIED);
}
int main(){return 0;}
