/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/HONESTY.hpp"
using namespace SWE::HONESTY;
constexpr OBSERVATION complete{"license headers","revision","revision","fixture",5,5,5,0};
static_assert(REPORT(complete)==STATUS::PASS);
static_assert(REPORT({"license headers","new","old","fixture",5,5,5,0})==STATUS::HOLD);
static_assert(REPORT({"license headers","rev","rev","fixture",5,4,4,0})==STATUS::HOLD);
static_assert(REPORT({"license headers","rev","rev","fixture",5,5,4,1})==STATUS::FAIL);
static_assert(REPORT({"license headers","rev","rev","fixture",5,5,5,1})==STATUS::HOLD);
static_assert(REPORT({"license headers","rev","rev","fixture",0,0,0,0})==STATUS::HOLD);
static_assert(!VERIFY({complete,STATUS::HOLD}));
static_assert(VERIFY({complete,STATUS::PASS}));
static_assert(VALID(complete));
constexpr OBSERVATION incomplete{"license headers","revision","revision","fixture",5,4,4,0};
static_assert(VALID(incomplete)&&REPORT(incomplete)==STATUS::HOLD);
static_assert(!VALID(OBSERVATION{"license headers","new","old","fixture",5,5,5,0}));
static_assert(CLASSIFY({complete,complete,"method","method","inputs","inputs"})==REPEAT::REDUNDANT);
static_assert(CLASSIFY({complete,complete,"method","different","inputs","inputs"})==REPEAT::DISTINCT);
static_assert(CLASSIFY({complete,complete,"method","method","inputs","different"})==REPEAT::DISTINCT);
static_assert(CLASSIFY({incomplete,complete,"method","method","inputs","inputs"})==REPEAT::HOLD);
static_assert(IMPROVED({complete,complete,4,1,"review units","equivalence fixture"}));
static_assert(!IMPROVED({complete,incomplete,4,1,"review units","equivalence fixture"}));
static_assert(!IMPROVED({complete,complete,4,0,"review units","equivalence fixture"}));
static_assert(!IMPROVED({complete,complete,4,1,"review units",nullptr}));
static_assert(VALID(PAIN{"repeated work","fixture",RESPONSE::REVIEW}));
static_assert(VALID(PAIN{"fatigue","fixture",RESPONSE::REST}));
static_assert(!VALID(PAIN{"friction","fixture",RESPONSE::HOLD}));
static_assert(!PUBLISHABLE(PRIVATE{},"rev","destination"));
constexpr PRIVATE permission{"rev","destination",CONSENT::GRANTED,"authorization fixture"};
static_assert(PUBLISHABLE(permission,"rev","destination"));
static_assert(!PUBLISHABLE(permission,"other","destination"));
static_assert(!PUBLISHABLE(permission,"rev","other"));
static_assert(!PUBLISHABLE({"rev","destination",CONSENT::GRANTED,nullptr},"rev","destination"));
static_assert(!PUBLISHABLE({"rev","destination",CONSENT::DENIED,"fixture"},"rev","destination"));
static_assert(!PUBLISHABLE({"rev","destination",CONSENT::WITHDRAWN,"fixture"},"rev","destination"));
constexpr PRIVATE release{"revision","destination",CONSENT::GRANTED,"fixture"};
constexpr WHOLEISM withheld{{complete,STATUS::PASS},{},DISCLOSURE::WITHHELD,nullptr};
constexpr WHOLEISM shared{{complete,STATUS::PASS},release,DISCLOSURE::SHARED,"destination"};
constexpr WHOLEISM false_claim{{complete,STATUS::FAIL},release,DISCLOSURE::SHARED,"destination"};
static_assert(GUARD(withheld)==STATUS::PASS);
static_assert(RECONCILE(withheld)==REALITY::UNASSESSED);
static_assert(GUARD(shared)==STATUS::PASS);
static_assert(RECONCILE(shared)==REALITY::CONSISTENT);
static_assert(GUARD(false_claim)==STATUS::FAIL);
static_assert(RECONCILE(false_claim)==REALITY::CONTRADICTED);
static_assert(GUARD({{complete,STATUS::PASS},{},DISCLOSURE::SHARED,"destination"})==STATUS::FAIL);
static_assert(GUARD({{complete,STATUS::PASS},release,DISCLOSURE::UNSPECIFIED,"destination"})==STATUS::HOLD);
static_assert(!ESTABLISHED({REALITY::CONTRADICTED,nullptr,true}));
static_assert(!ESTABLISHED({REALITY::CONTRADICTED,"fixture",false}));
static_assert(!ESTABLISHED({REALITY::UNASSESSED,"fixture",true}));
static_assert(ESTABLISHED({REALITY::CONTRADICTED,"synthetic intent witness",true}));
int main(){return VERIFY({complete,STATUS::PASS})?0:1;}
