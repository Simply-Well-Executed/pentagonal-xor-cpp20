// SPDX-License-Identifier: 0BSD
#include "BINARY64_ATTEST_R06.hpp"
#include "INTERVAL_WITNESS_R06.hpp"
#include "Q62_REDUCED_R06.hpp"
#include "REGRESSION_CUSTODY_R06.hpp"
#include "CORE_POLARITY.hpp"
using namespace milletstoned::lot17;
int main(){
 Custody c{};
 if(!probes_ok(binary64_probe()))return 1;
 if(!dyadic_witnesses()||!root_witnesses()||!derivative_witness())return 2;
 if(!exhaustive_reduced())return 3;
 if(!custody_witness()||!milletstoned::coreao_polarity_witness())return 4;
 if(!stage(c,{1,15,true})||!commit(c)||!c.published.accepted)return 5;
 return 0;
}
