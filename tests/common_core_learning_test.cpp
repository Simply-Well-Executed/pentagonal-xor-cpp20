/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL.hpp"
using namespace SWE::EDUCATION;
constexpr EVIDENCE ok{STATUS::PASS,"fixture"};
constexpr QUALIFICATION q0{63,100,"frozen rubric","baseline", {STATUS::PASS,"q0"}};
constexpr QUALIFICATION q1{64,100,"frozen rubric","practice", {STATUS::PASS,"q1"}};
constexpr QUALIFICATION q2{65,100,"frozen rubric","practice again", {STATUS::PASS,"q2"}};
constexpr PRACTUM p1{{q0,q1},ok,ok},p2{{q1,q2},ok,ok};
constexpr LADDER l1{{p1},nullptr},l2{{p2},&l1};
constexpr FORMAL_EDUCATION f{ok,ok,ok,ok,ok,ok,q0};
constexpr CAPSTONE cap{ok,ok,ok,ok,ok,"q2"};
constexpr COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL model{{{f,{&l2}},ok},cap};
static_assert(QUALIFIED(model,2));
static_assert(!QUALIFIED(model,1));
static_assert(CERTIFIED(p1)&&LEARNING(p1)==SKILL::LEARNED);
static_assert(!MASTERY(GROWTH({q1,q1})));
static_assert(GROWTH({q2,q1}).regression==1);
constexpr QUALIFICATION changed{65,100,"different rubric","",ok};
static_assert(!GROWTH({q1,changed}).comparable);
constexpr COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL unsafe{{{f,{&l2}},ok},{ok,ok,ok,{},ok,"q2"}};
static_assert(!QUALIFIED(unsafe,2));
constexpr COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL wrong{{{f,{&l2}},ok},{ok,ok,ok,ok,ok,"q1"}};
static_assert(!QUALIFIED(wrong,2));
static_assert(ELIGIBLE({true,true,false})&&!ACCESSIBLE({true,true,false}));
constexpr PRIDE pride{ok,{STATUS::FAIL,"failure"},ok,RETURN_STATUS::RETURNED,{STATUS::PASS,"retry"},ok};
static_assert(REFLECTION(pride));
static_assert(EARNED({pride,RECOVERY::INDEPENDENT,ok}));
static_assert(!EARNED({pride,RECOVERY::ASSISTED,ok}));
static_assert(!EARNED({pride,RECOVERY::UNKNOWN,ok}));
constexpr PRIDE pause{ok,{STATUS::FAIL,"failure"},ok,RETURN_STATUS::PAUSED,{},ok};
static_assert(!REFLECTION(pause));
static_assert(JUGGLED({3,ok})&&!JUGGLED({2,ok}));
static_assert(EFFICIENT({4,1,ok,ok,ok}));
static_assert(!EFFICIENT({4,1,ok,ok,{}}));
static_assert(!EFFICIENT({4,0,ok,ok,ok}));
int main(){return QUALIFIED(model,2)?0:1;}

