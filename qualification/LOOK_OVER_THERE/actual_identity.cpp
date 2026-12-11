// SPDX-License-Identifier: 0BSD
#include "GLONASS_LOOK_OVER_THERE_R02.hpp"
namespace LOT=GLONASS::LINKING_LOOK_OVER_THERE;
static_assert(&LOT::admit<1,1,1> == &LOT::SOURCE::admit<1,1,1>);
static_assert(&LOT::WAL::ADMIT<1,1,1> == &LOT::SOURCE::F::ADMIT<1,1,1>);
static_assert(LOT::fixtures());
