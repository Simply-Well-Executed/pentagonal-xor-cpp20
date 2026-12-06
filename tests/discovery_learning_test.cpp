// SPDX-License-Identifier: 0BSD
#include "../shared/DISCOVERY_LEARNING.hpp"
namespace {
using namespace swe::discovery_learning;
constexpr RUN complete{1,0,8,{
    {STAGE::CURIOSITY,1,RESULT::PASS},
    {STAGE::PRACTICUM,2,RESULT::PASS},
    {STAGE::DISCOVERY,3,RESULT::PASS},
    {STAGE::ABSTRACTION,4,RESULT::PASS},
    {STAGE::TRANSFER,5,RESULT::PASS},
    {STAGE::IMPLEMENTATION,6,RESULT::PASS},
    {STAGE::VALIDATION,7,RESULT::PASS},
    {STAGE::CONTINUITY,8,RESULT::PASS}},false};
static_assert(REVIEW(complete)==DECISION::COMPLETE);
static_assert(REVIEW({2,0,0,{},false})==DECISION::ADVANCE);
static_assert(REVIEW({2,0,0,{},true})==DECISION::STOP);
static_assert(REVIEW({0,0,0,{},false})==DECISION::HOLD);
static_assert(REVIEW({2,2,0,{},false})==DECISION::HOLD);
static_assert(REVIEW({2,1,9,{},false})==DECISION::HOLD);
static_assert(REVIEW({2,1,1,{{STAGE::PRACTICUM,1,RESULT::PASS}},false})==DECISION::HOLD);
static_assert(REVIEW({2,1,1,{{STAGE::CURIOSITY,0,RESULT::PASS}},false})==DECISION::HOLD);
static_assert(REVIEW({2,1,1,{{STAGE::CURIOSITY,1,RESULT::FAIL}},false})==DECISION::HOLD);
static_assert(REVIEW({2,1,1,{{STAGE::CURIOSITY,1,RESULT::UNKNOWN}},false})==DECISION::HOLD);
constexpr auto guide=PRACTICUM(100);
static_assert(guide.waist.whole==66 && guide.waist.remainder==4 && guide.waist.denominator==6);
static_assert(guide.feet.whole==100 && guide.feet.remainder==0);
}
int main() { return 0; }
