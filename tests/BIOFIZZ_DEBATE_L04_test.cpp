/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_DEBATE_L01.hpp"
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32)
#error Native Windows MSVC only
#endif
#if !defined(_M_IX86) && !defined(_M_X64)
#error Native Win32 or AMD64 required
#endif
// L04 PREPARATION ONLY. Literal expected outcomes, not a selector.
namespace D=GLONASS::BIOFIZZ::DEBATE_L01;
using U=D::U; using P=D::Presence; using K=D::Kind;
static_assert('0'==48 && '1'==49 && 'N'==78 && 'U'==85 && 'L'==76);
enum class Input:U { absent,empty,unknown,two,minus_one,bad_tag,zero,one,null_token };
enum class Result:U { hold,reject,match0,match1,pair };
enum class Reason:U { ok,no_request,bad_request,need_member,extra_slot,profile,bad_field,range,need_proof,stale,conflict,bad_binding };
enum class Role:U { none,left,right };
struct Expect { const char* id; Input input; K kind; Result result; Reason reason; U key; Role role; };
// G03/G06 are representative malformed decoder inputs, not raw TSV tags.
constexpr D::Token token(Input i) noexcept {
 switch(i){
 case Input::absent:return {};
 case Input::empty:return {P::present,0ULL,{}};
 case Input::unknown:return {P::present,1ULL,{'?'}};
 case Input::two:return {P::present,1ULL,{'2'}};
 case Input::minus_one:return {P::present,2ULL,{'-','1'}};
 case Input::bad_tag:return {static_cast<P>(2ULL),1ULL,{'1'}};
 case Input::zero:return {P::present,1ULL,{'0'}};
 case Input::one:return {P::present,1ULL,{'1'}};
 case Input::null_token:return {P::present,4ULL,{'N','U','L','L'}};
 }
 return {static_cast<P>(2ULL),0ULL,{}};
}
constexpr Expect cases[]={
 {"G01",Input::absent,K::missing,Result::hold,Reason::no_request,0ULL,Role::none},
 {"G02",Input::empty,K::invalid,Result::reject,Reason::bad_request,0ULL,Role::none},
 {"G03",Input::unknown,K::invalid,Result::reject,Reason::bad_request,0ULL,Role::none},
 {"G04",Input::two,K::invalid,Result::reject,Reason::bad_request,0ULL,Role::none},
 {"G05",Input::minus_one,K::invalid,Result::reject,Reason::bad_request,0ULL,Role::none},
 {"G06",Input::bad_tag,K::invalid,Result::reject,Reason::bad_request,0ULL,Role::none},
 {"Z01",Input::zero,K::zero,Result::match0,Reason::ok,0x014C010BULL,Role::left},
 {"O01",Input::one,K::one,Result::match1,Reason::ok,0x8664020BULL,Role::right},
 {"O02",Input::one,K::one,Result::hold,Reason::need_member,0ULL,Role::none},
 {"O03",Input::one,K::one,Result::reject,Reason::extra_slot,0ULL,Role::none},
 {"O04",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O05",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O06",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O07",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O08",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O09",Input::one,K::one,Result::reject,Reason::profile,0ULL,Role::none},
 {"O10",Input::one,K::one,Result::reject,Reason::bad_field,0ULL,Role::none},
 {"O11",Input::one,K::one,Result::reject,Reason::bad_field,0ULL,Role::none},
 {"O12",Input::one,K::one,Result::reject,Reason::range,0ULL,Role::none},
 {"O13",Input::one,K::one,Result::reject,Reason::range,0ULL,Role::none},
 {"O14",Input::one,K::one,Result::reject,Reason::range,0ULL,Role::none},
 {"O15",Input::one,K::one,Result::hold,Reason::need_proof,0ULL,Role::none},
 {"O16",Input::one,K::one,Result::hold,Reason::stale,0ULL,Role::none},
 {"O17",Input::one,K::one,Result::reject,Reason::conflict,0ULL,Role::none},
 {"O18",Input::one,K::one,Result::reject,Reason::bad_binding,0ULL,Role::none},
 {"N01",Input::null_token,K::null_operand,Result::pair,Reason::ok,0x014C010B8664020BULL,Role::none},
 {"N04",Input::null_token,K::null_operand,Result::hold,Reason::need_member,0ULL,Role::none},
 {"N20",Input::null_token,K::null_operand,Result::reject,Reason::bad_binding,0ULL,Role::none},
};
// Synthetic observation schema for a future adapter, not an ABI or authority.
struct Record { U key; Role role; U generation; };
struct Observation { Result result; Reason reason; bool has_fresh; Record fresh; Record prior_after; };
constexpr bool same(Record a,Record b) noexcept {
 return a.key==b.key&&a.role==b.role&&a.generation==b.generation;
}
constexpr bool positive(Result r) noexcept {
 return r==Result::match0||r==Result::match1||r==Result::pair;
}
constexpr bool agrees(const Expect& e,Record prior,const Observation& o) noexcept {
 if(o.result!=e.result||o.reason!=e.reason||!same(prior,o.prior_after))return false;
 if(!positive(e.result))return !o.has_fresh;
 return o.has_fresh&&o.fresh.key==e.key&&o.fresh.role==e.role;
}
// No comparator is called. Synthetic observations test the checking harness.
// Deliberately retain a previously selected RIGHT record for every challenge.
constexpr bool harness() noexcept {
 constexpr Record prior{0x8664020bULL,Role::right,17ULL};
 U count=0ULL,held=0ULL,rejected=0ULL,passed=0ULL;
 for(const auto& e:cases){
  auto t=token(e.input);
  const auto before=t;
  const K actual=D::decode(t);
  if(actual!=e.kind)return false;
  U numeric=~0ULL;
  const bool got=D::numeric(actual,numeric);
  if(e.kind==K::one){if(!got||numeric!=1ULL)return false;}
  else if(e.kind==K::zero){if(!got||numeric!=0ULL)return false;}
  else if(got||numeric!=~0ULL)return false;
  if(t.presence!=before.presence||t.length!=before.length)return false;
  for(U i=0ULL;i<4ULL;++i)if(t.bytes[i]!=before.bytes[i])return false;
  const bool fresh=positive(e.result);
  const Observation good{e.result,e.reason,fresh,{e.key,e.role,18ULL},prior};
  if(!agrees(e,prior,good))return false;
  auto corrupted=good;
  corrupted.prior_after.generation=19ULL;
  if(agrees(e,prior,corrupted))return false;
  corrupted=good; corrupted.prior_after.key=0ULL;
  if(agrees(e,prior,corrupted))return false;
  corrupted=good; corrupted.prior_after.role=Role::left;
  if(agrees(e,prior,corrupted))return false;
  corrupted=good; corrupted.has_fresh=!fresh;
  if(agrees(e,prior,corrupted))return false;
  corrupted=good; corrupted.reason=e.reason==Reason::ok?Reason::conflict:Reason::ok;
  if(agrees(e,prior,corrupted))return false;
  if(fresh){
   ++passed;
   corrupted=good; corrupted.fresh.key=0ULL;
   if(agrees(e,prior,corrupted))return false;
   corrupted=good; corrupted.fresh.role=e.role==Role::right?Role::left:Role::right;
   if(agrees(e,prior,corrupted))return false;
  }else{
   corrupted=good; corrupted.has_fresh=true; corrupted.fresh=prior;
   if(agrees(e,prior,corrupted))return false;
   if(e.result==Result::hold)++held; else ++rejected;
  }
  ++count;
 }
 return count==28ULL&&held==5ULL&&rejected==20ULL&&passed==3ULL;
}
static_assert(harness());
int main(){return harness()?0:1;}
