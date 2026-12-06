// SPDX-License-Identifier: 0BSD
#include "../shared/HUALAO_GATE.hpp"
#include "../shared/KEY_PAIRS.hpp"
#include "../shared/CHROMOTID.hpp"
namespace H=HUALAO_GATE;
namespace S=swe::SigmaSwarmingPi;
constexpr rejuvinate::evidence review{true,true,true,true,true,true};
constexpr H::EVIDENCE gates{DOGMA::CENTRAL_DOGMA,KEY_PAIRS::SIGNED::INVARIANT,
    KEY_PAIRS::CERTIFICATION::VALID,SHARED_SECRET::VALIDATOR::VALID,true};
static_assert(H::RECEIPT{}.LAP==H::NULL0);
static_assert(H::RECEIPT{}.state==H::STATE::READY);
static_assert(H::BEST_TEST(gates,S::acron_fixture,review,0).state==H::STATE::SUCCESS);
static_assert(H::BEST_TEST({},S::acron_fixture,review,0).state==H::STATE::HOLD);
static_assert(H::BEST_TEST(gates,S::acron_fixture,review,1).LAP==0);
static_assert(H::BEST_TEST(gates,S::acron_fixture,{},0).state==H::STATE::HOLD);
static_assert(H::BEST_TEST(gates,{false,S::Route::hold,{}},review,0).state==H::STATE::HOLD);
int main(){
    unsigned cleanup=0;
    auto finalizer=[&]() noexcept {++cleanup;};
    {swe::REJOIYCE guard{finalizer};guard.CLEAN();guard.CLEAN();}
    auto runtime=gates;runtime.REJOIYCE=cleanup==1;
    const auto r=H::BEST_TEST(runtime,S::acron_fixture,review,0);
    return r.state==H::STATE::SUCCESS && r.LAP==1 && cleanup==1?0:1;
}
