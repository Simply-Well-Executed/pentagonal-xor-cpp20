/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32)
#error Native Windows MSVC only
#endif
#if !defined(_M_IX86) && !defined(_M_X64)
#error Native Win32 or AMD64 required
#endif
// Same-author supplemental synthetic fixture, not a selector or resolver.
// R01 remains unchanged. No external authority can be established here.
namespace GLONASS::BIOFIZZ::DEBATE_L04_FRESHNESS_R02 {
using U=unsigned long long;
static_assert(sizeof(U)==8 && ~0ULL==0xffffffffffffffffULL);
enum class Result:U { hold,reject,match0,match1,pair };
enum class Reason:U { ok,need_member,conflict };
enum class Role:U { none,left,right };
struct Witness { U run,sequence,generation,cohort,left_ref,right_ref; };
struct Record { U key; Role role; Witness witness; };
struct Expected { Result result; Reason reason; bool has_expected; Record fresh; };
struct Observation { Result result; Reason reason; bool has_fresh; Record fresh,prior_after; };
constexpr bool same_identity(Witness a,Witness b) noexcept {
 return a.run==b.run&&a.sequence==b.sequence;
}
constexpr bool same(Witness a,Witness b) noexcept {
 return same_identity(a,b)&&a.generation==b.generation&&a.cohort==b.cohort
  &&a.left_ref==b.left_ref&&a.right_ref==b.right_ref;
}
constexpr bool same(Record a,Record b) noexcept {
 return a.key==b.key&&a.role==b.role&&same(a.witness,b.witness);
}
constexpr bool positive(Result r) noexcept {
 return r==Result::match0||r==Result::match1||r==Result::pair;
}
// Zero is an absent synthetic reference in this fixture, not a real ABI.
constexpr bool well_formed(Record r,Result decision) noexcept {
 const Witness w=r.witness;
 if(w.run==0ULL||w.sequence==0ULL||w.cohort==0ULL)return false;
 switch(decision){
 case Result::match0:return r.role==Role::left&&w.left_ref!=0ULL&&w.right_ref==0ULL;
 case Result::match1:return r.role==Role::right&&w.left_ref==0ULL&&w.right_ref!=0ULL;
 case Result::pair:return r.role==Role::none&&w.left_ref!=0ULL&&w.right_ref!=0ULL;
 default:return false;
 }
}
// Expected is a separate fixture input; matching does not authenticate it.
// The pair (run,sequence) is a synthetic identity within this fixture only.
constexpr bool agrees(const Expected& e,const Record& prior,const Observation& o) noexcept {
 if(e.result!=o.result||e.reason!=o.reason||!same(prior,o.prior_after))return false;
 if(!positive(e.result)){
  if(e.result!=Result::hold&&e.result!=Result::reject)return false;
  return !e.has_expected&&!o.has_fresh;
 }
 if(!e.has_expected||!o.has_fresh||!well_formed(e.fresh,e.result))return false;
 if(same_identity(e.fresh.witness,prior.witness))return false;
 return same(e.fresh,o.fresh);
}
struct Scenario { const char* id; Expected e; };
constexpr Record prior{0x8664020bULL,Role::right,{71ULL,8ULL,17ULL,41ULL,0ULL,201ULL}};
constexpr Scenario cases[]={
 {"Z01",{Result::match0,Reason::ok,true,{0x014c010bULL,Role::left,{72ULL,1ULL,18ULL,41ULL,101ULL,0ULL}}}},
 {"O01",{Result::match1,Reason::ok,true,{0x8664020bULL,Role::right,{72ULL,2ULL,18ULL,41ULL,0ULL,201ULL}}}},
 {"N01",{Result::pair,Reason::ok,true,{0x014c010b8664020bULL,Role::none,{72ULL,3ULL,18ULL,41ULL,101ULL,201ULL}}}},
 {"O02",{Result::hold,Reason::need_member,false,{}}},
 {"O17",{Result::reject,Reason::conflict,false,{}}},
 // Same key, role, run, generation, cohort and source; distinct sequence.
 {"O01",{Result::match1,Reason::ok,true,{0x8664020bULL,Role::right,{71ULL,9ULL,17ULL,41ULL,0ULL,201ULL}}}}
};
constexpr bool rejected(const Expected& e,const Observation& o,U& count) noexcept {
 if(agrees(e,prior,o))return false;
 ++count;return true;
}
constexpr bool challenge() noexcept {
 U good_count=0ULL,bad_count=0ULL;
 for(const auto& s:cases){
  const Expected e=s.e;
  const bool fresh=positive(e.result);
  const Observation good{e.result,e.reason,e.has_expected,e.fresh,prior};
  if(!agrees(e,prior,good))return false;
  ++good_count;
  Observation bad=good;
  bad.result=e.result==Result::hold?Result::reject:Result::hold;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.reason=e.reason==Reason::ok?Reason::conflict:Reason::ok;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.has_fresh=!good.has_fresh;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.prior_after.key=0ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.prior_after.role=Role::left;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.prior_after.witness.generation=19ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.prior_after.witness.sequence=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  if(!fresh){
   bad=good;bad.has_fresh=true;bad.fresh=prior;
   if(!rejected(e,bad,bad_count))return false;
   continue;
  }
  bad=good;bad.fresh.key=0ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.role=e.fresh.role==Role::right?Role::left:Role::right;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.generation=e.fresh.witness.generation==17ULL?18ULL:17ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.generation=19ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.run=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.sequence=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.cohort=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.left_ref=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh.witness.right_ref=999ULL;
  if(!rejected(e,bad,bad_count))return false;
  bad=good;bad.fresh=prior;
  if(!rejected(e,bad,bad_count))return false;
  Expected changed=e;changed.has_expected=false;
  if(!rejected(changed,good,bad_count))return false;
  // Even matching observation/expectation cannot reuse the prior identity.
  changed=e;changed.fresh.witness.run=prior.witness.run;
  changed.fresh.witness.sequence=prior.witness.sequence;
  bad=good;bad.fresh=changed.fresh;
  if(!rejected(changed,bad,bad_count))return false;
  changed=e;changed.fresh.witness.cohort=0ULL;bad=good;bad.fresh=changed.fresh;
  if(!rejected(changed,bad,bad_count))return false;
  changed=e;
  if(e.result==Result::match1)changed.fresh.witness.right_ref=0ULL;
  else changed.fresh.witness.left_ref=0ULL;
  bad=good;bad.fresh=changed.fresh;
  if(!rejected(changed,bad,bad_count))return false;
 }
 return good_count==6ULL&&bad_count==100ULL;
}
static_assert(challenge());
}
int main(){return GLONASS::BIOFIZZ::DEBATE_L04_FRESHNESS_R02::challenge()?0:1;}
