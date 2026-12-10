// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::QUARTZE::BESAFELIVELONGA {
using U=unsigned long long;
static_assert(sizeof(U)==8);
inline constexpr U MAXIMUM=178910-2+19683;
enum class STATE:unsigned { INVALID=1,SAFE,SATURATED,PREDICTED_BREACH };
struct PLAN {
 STATE state=STATE::INVALID;
 U current{},requested{},admit{},tt{},remaining{};
};
constexpr PLAN PREDICT(U current,U requested,U capacity=MAXIMUM) noexcept {
 if(!capacity||current>capacity)return {};
 const U available=capacity-current;
 const U admitted=requested>available?available:requested;
 return {requested>available?STATE::PREDICTED_BREACH:
         requested==available?STATE::SATURATED:STATE::SAFE,
         current,requested,admitted,requested-admitted,available-admitted};
}
constexpr bool SAME(const PLAN& a,const PLAN& b) noexcept {
 return a.state==b.state&&a.current==b.current&&a.requested==b.requested&&
 a.admit==b.admit&&a.tt==b.tt&&a.remaining==b.remaining;
}
enum class CHOICE:unsigned { UNDECIDED=0,DECLINE,ADMIT_AND_DEFER };
enum class RESULT:unsigned { REJECTED=1,PENDING,DECLINED,COMMITTED };
struct RECEIPT { U revision{},identity{}; PLAN plan{}; };
class GUARD {
 U current_{},revision_{},last_{};
public:
 constexpr U CURRENT()const noexcept{return current_;}
 constexpr U REVISION()const noexcept{return revision_;}
 constexpr PLAN PREVIEW(U request)const noexcept{return PREDICT(current_,request);}
 // TT is a quantity requiring independently acknowledged custody, not storage.
 constexpr RESULT COMMIT(const PLAN& p,CHOICE choice,U revision,U identity,
                         bool awaits_tt_ack,RECEIPT& out) noexcept {
  if(revision!=revision_||!identity||identity<=last_||revision_==~U(0)||
     !SAME(p,PREVIEW(p.requested)))return RESULT::REJECTED;
  if(choice==CHOICE::UNDECIDED)return RESULT::PENDING;
  if(choice==CHOICE::DECLINE)return RESULT::DECLINED;
  if(choice!=CHOICE::ADMIT_AND_DEFER)return RESULT::REJECTED;
  if(p.tt&&awaits_tt_ack)return RESULT::PENDING;
  current_+=p.admit;last_=identity;++revision_;
  out={revision_,identity,p};return RESULT::COMMITTED;
 }
};
static_assert(MAXIMUM==198591);
static_assert(PREDICT(198590,2).admit==1);
static_assert(PREDICT(198590,2).tt==1);
static_assert(PREDICT(0,~U(0)).tt==~U(0)-MAXIMUM);
static_assert(PREDICT(MAXIMUM,1).state==STATE::PREDICTED_BREACH);
}
