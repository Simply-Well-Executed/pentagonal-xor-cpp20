/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::SDC04_PERSISTENCE_TRACE_R01 {
using U=unsigned long long;using I=long long;using B=unsigned char;
static_assert(sizeof(U)==8&&sizeof(I)==8&&sizeof(B)==1);
inline constexpr U PAGE=4096ULL,MAX_FILE=0x7fffffffffffffffULL,MAX_PAGES=MAX_FILE/PAGE;
inline constexpr U MAX_DATA=64ULL,MAX_EVENTS=3ULL*MAX_DATA+7ULL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,NATIVE_IO_ENABLED=false;
// Opaque fixture bytes, never canonical SDC01 wire data.
struct Page {B byte[PAGE]{};};
constexpr U first_difference(const Page& a,const Page& b) noexcept {
 for(U j=0ULL;j<PAGE;++j)if(a.byte[j]!=b.byte[j])return j;
 return PAGE;
}
struct Extent {U offset{},end{};constexpr bool operator==(const Extent&)const=default;};
constexpr bool extent(I first,I count,Extent& out) noexcept {
 if(first<0LL||count<=0LL)return false;
 const U p=static_cast<U>(first),n=static_cast<U>(count);
 if(p>MAX_PAGES||n>MAX_PAGES-p)return false;
 out={p*PAGE,(p+n)*PAGE};return true;
}
struct Plan {U file{},generation{},lease{};I first{},data_pages{};};
enum class Stage:U {validate,reserve,data_write,data_read,barrier_a,seal_write,seal_read,barrier_b,final_read};
enum class Outcome:U {not_dispatched,unknown,failed,success};
enum class Status:U {short_missing,short_trust,short_resource,short_uncertain,reject_range,reject_binding,reject_trace,candidate_only};
// offset and EOF are signed observed values, not a trusted source of addresses.
// Count/error presence is separate from their numerical value. Difference PAGE means
// an external full-page comparison matched. No actual authentication or I/O here.
struct Event {
 Stage stage{};Outcome outcome{};
 U file{},generation{},lease{};
 I offset{},before{},after{};
 U requested{},count{},error{},difference{};
 bool count_present{},error_present{},difference_present{};
 constexpr bool operator==(const Event&)const=default;
};
struct Trace {Event item[MAX_EVENTS]{};U used{};};
struct Step {Stage stage{};U offset{},before{},after{},requested{};bool read{};};
struct Report {
 Status status{Status::short_missing};U accepted{},first_issue{};
 bool possible_mutation{},trailing_after_issue{},retain_lease{};
};
constexpr bool write_stage(Stage s) noexcept {return s==Stage::data_write||s==Stage::seal_write;}
constexpr bool requires_grounding(Status s) noexcept {
 return s==Status::short_missing||s==Status::short_trust||s==Status::short_resource||s==Status::short_uncertain;
}
constexpr bool plan_extent(const Plan& p,Extent& e) noexcept {
 if(p.data_pages<1LL||p.data_pages>static_cast<I>(MAX_DATA))return false;
 return extent(p.first,p.data_pages+1LL,e);
}
constexpr U steps(const Plan& p) noexcept {
 Extent e{};return plan_extent(p,e)?3ULL*static_cast<U>(p.data_pages)+7ULL:0ULL;
}
// One data write/read pair per page; then A, seal write/read, B, all pages re-read.
// Barriers are file-wide requests. Their offset denotes the end, not a seek.
constexpr bool expected(const Plan& p,U i,Step& out) noexcept {
 Extent e{};if(!plan_extent(p,e)||i>=steps(p))return false;
 const U n=static_cast<U>(p.data_pages),base=e.offset,dend=base+n*PAGE;
 Step s{};
 if(i<2ULL)s={i==0ULL?Stage::validate:Stage::reserve,base,base,base,0ULL,false};
 else if(i<2ULL+2ULL*n){
  const U j=(i-2ULL)/2ULL,pos=base+j*PAGE;
  const bool rd=(i-2ULL)%2ULL!=0ULL;
  s={rd?Stage::data_read:Stage::data_write,pos,rd?pos+PAGE:pos,pos+PAGE,PAGE,rd};
 }else if(i==2ULL+2ULL*n)s={Stage::barrier_a,dend,dend,dend,0ULL,false};
 else if(i==3ULL+2ULL*n)s={Stage::seal_write,dend,dend,e.end,PAGE,false};
 else if(i==4ULL+2ULL*n)s={Stage::seal_read,dend,e.end,e.end,PAGE,true};
 else if(i==5ULL+2ULL*n)s={Stage::barrier_b,e.end,e.end,e.end,0ULL,false};
 else s={Stage::final_read,base+(i-(6ULL+2ULL*n))*PAGE,e.end,e.end,PAGE,true};
 out=s;return true;
}
constexpr bool matches(const Event& a,const Step& s) noexcept {
 return a.offset>=0LL&&a.before>=0LL&&a.after>=0LL&&
  static_cast<U>(a.offset)==s.offset&&static_cast<U>(a.before)==s.before&&
  static_cast<U>(a.after)==s.after&&a.requested==s.requested&&
  a.count_present==(s.requested!=0ULL)&&a.count==s.requested&&
  !a.error_present&&a.error==0ULL&&a.difference_present==s.read&&
  a.difference==(s.read?PAGE:0ULL);
}
// Reviewer only: never dispatches, consumes, retries, releases a lease or acknowledges.
// Any write-shaped/unknown-stage evidence after a stop is conservatively retained;
// scanning a bounded suffix does not accept it as execution order.
constexpr Report review(const Plan& p,const Trace& t) noexcept {
 if(t.used>MAX_EVENTS)return {Status::short_uncertain,0ULL,0ULL,true,true,true};
 bool possible=false;
 for(U i=0ULL;i<t.used;++i){
  const auto& a=t.item[i];
  if((write_stage(a.stage)||static_cast<U>(a.stage)>static_cast<U>(Stage::final_read))&&
      a.outcome!=Outcome::not_dispatched)possible=true;
 }
 const auto stop=[&](Status reason,U i) constexpr noexcept {
  return Report{possible?Status::short_uncertain:reason,i,i,possible,
    i<t.used&&t.used-i>1ULL,possible};
 };
 Extent e{};if(!plan_extent(p,e))return stop(Status::reject_range,0ULL);
 if(!p.file||!p.generation||!p.lease)return stop(Status::reject_binding,0ULL);
 const U total=steps(p);
 for(U i=0ULL;i<t.used;++i){
  Step s{};const auto& a=t.item[i];
  if(!expected(p,i,s)||a.stage!=s.stage)return stop(Status::reject_trace,i);
  if(a.file!=p.file||a.generation!=p.generation||a.lease!=p.lease)return stop(Status::reject_binding,i);
  if(static_cast<U>(a.outcome)>static_cast<U>(Outcome::success))return stop(Status::reject_trace,i);
  if(a.outcome!=Outcome::success){
   // An incomplete write-shaped prefix is never evidence of no mutation.
   if(a.outcome==Outcome::unknown)return stop(Status::short_uncertain,i);
   if(a.outcome==Outcome::not_dispatched)return stop(Status::short_missing,i);
   return stop(i==0ULL?Status::short_trust:i==1ULL?Status::short_resource:Status::short_uncertain,i);
  }
  if(!matches(a,s))return stop(Status::reject_trace,i);
 }
 if(t.used!=total)return stop(Status::short_missing,t.used);
 return {Status::candidate_only,total,total,possible,false,true};
}
}
