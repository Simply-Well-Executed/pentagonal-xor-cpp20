// SPDX-License-Identifier: 0BSD
#pragma once
#include "../REACTOR_FORMULIUM_REVISION_02.hpp"
#include "GLONASS_RETURN_04.hpp"
#include "../redux.hpp"
namespace DAVINCI::REACTOR::CENTRALBOOB {
using U=REDUX::U;
namespace A=GLONASS::RETURN_04;
namespace V=DAVINCI::REACTOR::LAB_V2;
enum class REASON { NONE, INVALID_COUNT, MISSING_ID, DUPLICATE_ID,
 EQUIVALENCE_NOT_ESTABLISHED, SOURCE_MISMATCH, ARITHMETIC_OVERFLOW, DEPENDENCY_INVALID,
 NATIVE_TEST_NOT_RUN };
struct CONSUMER { U id{},formula_id{},input_id{},protocol_id{},unique{}; };
struct INPUT {
 U common{};
 unsigned count{};
 CONSUMER consumer[9]{};
 bool organize=true;
};
struct PLAN {
 INPUT source{};
 REDUX::Work work{};
 REDUX::Task task[10]{};
 REDUX::Schedule schedule{};
 unsigned tasks{};
 REASON reason=REASON::INVALID_COUNT;
 bool valid=false;
};
// Matching IDs are a caller-declared equivalence contract, not proof of
// numerical identity or purity. Source occurrences always remain separate.
constexpr PLAN ORGANIZE(INPUT in) noexcept {
 PLAN p{};p.source=in;
 if(!in.count||in.count>9)return p;
 U unique=0;
 for(unsigned i=0;i<in.count;++i){
  auto c=in.consumer[i];
  if(!c.id||!c.formula_id||!c.input_id||!c.protocol_id){
   p.reason=REASON::MISSING_ID;return p;
  }
  for(unsigned j=0;j<i;++j)if(c.id==in.consumer[j].id){
   p.reason=REASON::DUPLICATE_ID;return p;
  }
  if(in.organize&&in.common&&(c.formula_id!=in.consumer[0].formula_id||
     c.input_id!=in.consumer[0].input_id||c.protocol_id!=in.consumer[0].protocol_id)){
   p.reason=REASON::EQUIVALENCE_NOT_ESTABLISHED;return p;
  }
  if(c.unique>REDUX::limit-unique){p.reason=REASON::ARITHMETIC_OVERFLOW;return p;}
  unique+=c.unique;
 }
 p.work=REDUX::factorize(in.count,in.common,unique);
 if(p.work.status!=REDUX::Status::ok){p.reason=REASON::ARITHMETIC_OVERFLOW;return p;}
 if(in.organize&&in.common){
  p.task[0]={in.common,0};p.tasks=in.count+1;
  for(unsigned i=0;i<in.count;++i)p.task[i+1]={in.consumer[i].unique,1};
 }else{
  p.work.optimized=p.work.original;p.tasks=in.count;
  for(unsigned i=0;i<in.count;++i)p.task[i]={in.common+in.consumer[i].unique,0};
 }
 p.schedule=REDUX::analyze(p.task,p.tasks);
 if(p.schedule.status!=REDUX::Status::ok||p.schedule.work!=p.work.optimized){
  p.reason=REASON::DEPENDENCY_INVALID;return p;
 }
 p.reason=REASON::NONE;p.valid=true;return p;
}
constexpr bool SAME_INPUT(const INPUT& a,const INPUT& b) noexcept {
 if(a.count!=b.count||a.common!=b.common||a.organize!=b.organize)return false;
 for(unsigned i=0;i<9;++i){
  auto x=a.consumer[i],y=b.consumer[i];
  if(x.id!=y.id||x.formula_id!=y.formula_id||x.input_id!=y.input_id||
     x.protocol_id!=y.protocol_id||x.unique!=y.unique)return false;
 }
 return true;
}
constexpr bool VERIFY(const PLAN& p,const INPUT& source) noexcept {
 if(!p.valid||p.reason!=REASON::NONE||!SAME_INPUT(p.source,source))return false;
 auto q=ORGANIZE(source);
 if(!q.valid||q.tasks!=p.tasks||q.work.status!=p.work.status||
 q.work.original!=p.work.original||q.work.optimized!=p.work.optimized||
 q.schedule.status!=p.schedule.status||q.schedule.work!=p.schedule.work||
 q.schedule.critical_path!=p.schedule.critical_path)return false;
 for(unsigned i=0;i<q.tasks;++i)
  if(q.task[i].cost!=p.task[i].cost||q.task[i].predecessors!=p.task[i].predecessors||
     q.schedule.order[i]!=p.schedule.order[i]||q.schedule.finish[i]!=p.schedule.finish[i])return false;
 return true;
}
struct RECEIPT {
 PLAN plan{};
 bool conjunction=true;
 V::AUDIT laboratory{};
 bool plan_verified=false;
 REASON reason=REASON::NATIVE_TEST_NOT_RUN;
};
constexpr RECEIPT AUDIT(const INPUT& in,const V::AUDIT& lab) noexcept {
 auto p=ORGANIZE(in);bool pass=VERIFY(p,in);
 return {p,pass&&lab.GAME_READY(),lab,pass,
 pass?REASON::NATIVE_TEST_NOT_RUN:p.reason};
}
inline constexpr int PREVIEW_ROTATION=128;
constexpr INPUT SELECTED_FIXTURE() noexcept {
 INPUT in{};in.common=1;in.count=9;
 for(unsigned i=0;i<9;++i)in.consumer[i]={i+1,1,1,1,3};
 return in;
}
constexpr bool fixtures() noexcept {
 auto in=SELECTED_FIXTURE();auto p=ORGANIZE(in);
 if(!VERIFY(p,in)||p.work.original!=36||p.work.optimized!=28||
 p.schedule.critical_path!=4||p.tasks!=10)return false;
 auto ratio=REDUX::reduction(p.work.original,p.work.optimized);
 if(ratio.numerator!=2||ratio.denominator!=9)return false;
 auto corrupt=p;corrupt.task[1].predecessors=0;
 if(VERIFY(corrupt,in))return false;
 in.consumer[1].input_id=2;
 if(ORGANIZE(in).reason!=REASON::EQUIVALENCE_NOT_ESTABLISHED)return false;
 in.organize=false;auto independent=ORGANIZE(in);
 if(!independent.valid||independent.work.optimized!=36)return false;
 in.consumer[1].id=in.consumer[0].id;
 if(ORGANIZE(in).reason!=REASON::DUPLICATE_ID)return false;
 return A::EQUIVALENT({1,0,1,true},{92,23,100})&&
 !AUDIT(SELECTED_FIXTURE(),V::AUDIT{}).conjunction;
}
static_assert(fixtures());
}
// Planning only: no cache execution, threads, benchmarks or source mutation.
