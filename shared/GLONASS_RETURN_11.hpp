// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_10.hpp"
namespace DAVINCI::CONTINUITY {
using U=unsigned long long;
enum class CHOICE { NOT_EVALUATED, NO, YES };
enum class OUTCOME { OPEN, DECLINED, ACCEPTED, INVALID };
struct SECOND_HAND {
 U owner_id{};
 U proposal_id{};
 CHOICE choice=CHOICE::NOT_EVALUATED;
};
struct WITNESS {
 const WARDROBE::HAND* first=&WARDROBE::FIRST_HAND;
 SECOND_HAND second{};
 OUTCOME outcome=OUTCOME::OPEN;
 bool NOT_EVALUATED=true;
 bool INDEPENDENT=true;
};
constexpr WITNESS EVALUATE(SECOND_HAND s) noexcept {
 WITNESS w{};
 w.second=s;
 if(!s.owner_id||!s.proposal_id){w.outcome=OUTCOME::INVALID;return w;}
 switch(s.choice){
 case CHOICE::NOT_EVALUATED:return w;
 case CHOICE::NO:w.outcome=OUTCOME::DECLINED;break;
 case CHOICE::YES:w.outcome=OUTCOME::ACCEPTED;break;
 default:w.outcome=OUTCOME::INVALID;return w;
 }
 w.NOT_EVALUATED=false;
 return w;
}
// Choice is a supplied symbolic input, not inferred consent or evidence.
// Acceptance records a proposal decision; it cannot modify FIRST_HAND.
constexpr bool fixtures() noexcept {
 constexpr WITNESS w{};
 if(w.first!=&WARDROBE::FIRST_HAND||!w.INDEPENDENT||!w.NOT_EVALUATED||
 w.outcome!=OUTCOME::OPEN)return false;
 auto open=EVALUATE({1,2,CHOICE::NOT_EVALUATED});
 auto no=EVALUATE({1,2,CHOICE::NO});
 auto yes=EVALUATE({1,2,CHOICE::YES});
 auto invalid=EVALUATE({0,2,CHOICE::YES});
 if(open.outcome!=OUTCOME::OPEN||!open.NOT_EVALUATED||
 no.outcome!=OUTCOME::DECLINED||no.NOT_EVALUATED||
 yes.outcome!=OUTCOME::ACCEPTED||yes.NOT_EVALUATED||
 invalid.outcome!=OUTCOME::INVALID)return false;
 return no.first==w.first&&yes.first==w.first&&no.INDEPENDENT&&
 yes.INDEPENDENT&&WARDROBE::VALID(*w.first)&&
 EVALUATE({1,0,CHOICE::YES}).outcome==OUTCOME::INVALID;
}
static_assert(fixtures());
}
// No purchase, identity assignment, personal consent authentication,
// persistent history, or external action is implemented by this model.
