// SPDX-License-Identifier: 0BSD
#pragma once
#include "CELL.hpp"
#include "METRONOME.hpp"
namespace SWE::FACTORIO {
namespace C=::SWE::BIOLOGY::CELL;
namespace M=::SWE::METRONOME;
enum class AXIS : unsigned char { INPUT, PROCESS, LOGISTICS, QUALITY };
inline constexpr unsigned AXES=4, PER_AXIS=9, BATCH=36;
inline constexpr char SERIALIZED[]="FACTORIO/9:9:9:9|INPUT>PROCESS>LOGISTICS>QUALITY";
inline constexpr const char* GAME_REFERENCES[]{
 "https://wiki.factorio.com/",
 "https://wiki.factorio.com/Circuit_network",
 "https://wiki.factorio.com/Logistic_network",
 "https://wiki.factorio.com/Tutorial%3ACircuit_network_cookbook"
};
// A planning fixture, not an actual scheduler, game integration or GMP system.
// Preserve the canonical CELL slot and its reference state; never fill by analogy.
struct JOB { unsigned id; C::SLOT original; AXIS axis; };
struct LINE { JOB job[BATCH]; bool valid; };
constexpr LINE LINE_FOR(unsigned component) noexcept {
 LINE l{};
 if(component>=C::COMPONENTS)return l;
 for(unsigned i=0;i<BATCH;++i){
  unsigned index=component*BATCH+i;
  l.job[i]={index+1,C::REGISTRY_001.slot[index],static_cast<AXIS>(i/PER_AXIS)};
 }
 l.valid=true;return l;
}
enum class STATE : unsigned char { RETAINED, ASSIGNED };
struct WORKER { unsigned id,capacity; bool ready; };
struct ASSIGNMENT { JOB original; unsigned worker; STATE state; };
struct REPORT { ASSIGNMENT item[BATCH]; unsigned assigned,retained; bool valid; };
constexpr REPORT PLAN(LINE line,WORKER first,WORKER second) noexcept {
 REPORT r{};
 if(!line.valid||!first.id||!second.id||first.id==second.id)return r;
 auto a=M::ALLOCATE(BATCH,first.capacity,first.ready);
 auto b=M::ALLOCATE(a.retained,second.capacity,second.ready);
 for(unsigned i=0;i<BATCH;++i){
  unsigned id=i<a.assigned?first.id:i<a.assigned+b.assigned?second.id:0;
  r.item[i]={line.job[i],id,id?STATE::ASSIGNED:STATE::RETAINED};
 }
 r.assigned=a.assigned+b.assigned;r.retained=BATCH-r.assigned;r.valid=true;return r;
}
inline constexpr auto SINGLE=PLAN(LINE_FOR(0),{1,30,true},{2,30,false});
inline constexpr auto DUAL=PLAN(LINE_FOR(0),{1,30,true},{2,30,true});
static_assert(SINGLE.assigned==30&&SINGLE.retained==6);
static_assert(DUAL.assigned==36&&DUAL.retained==0);
static_assert(DUAL.item[30].worker==2&&DUAL.item[30].original.id==31);
static_assert(DUAL.item[30].original.original.reference.status==C::STATUS::UNFILLED);
static_assert(!PLAN(LINE_FOR(0),{1,30,true},{1,30,true}).valid);
static_assert(!LINE_FOR(9).valid);
inline constexpr bool ASSIGNED_MEANS_COMPLETED=false;
inline constexpr bool REAL_PARALLEL_EXECUTION=false;
inline constexpr bool CLONED_ASSISTANT_INSTANCES_CREATED=false;
inline constexpr bool GMP_RELEASE_AUTHORIZED=false;

namespace STATION {
 // GOLDENFOLD qualification scheduling: assignment is not completion.
 inline constexpr unsigned CAPACITY=5, PROOFING=9*9+1;
 inline constexpr unsigned SHIFTS=(PROOFING+CAPACITY-1)/CAPACITY;
 struct WINDOW { unsigned begin,count; };
 constexpr WINDOW TRIM(unsigned cursor,unsigned capacity) noexcept {
  if(cursor>=PROOFING||!capacity)return {cursor,0};
  const unsigned limit=capacity<CAPACITY?capacity:CAPACITY;
  const unsigned remaining=PROOFING-cursor;
  return {cursor,limit<remaining?limit:remaining};
 }
 struct FIXTURE { unsigned id,fault,phase; bool composite,valid; };
 constexpr FIXTURE FIXTURE_FOR(unsigned cursor) noexcept {
  if(cursor>=PROOFING)return {};
  if(cursor==PROOFING-1)return {cursor+1,0,0,true,true};
  return {cursor+1,cursor/9+1,cursor%9+1,false,true};
 }
 enum class RESULT : unsigned char { UNTESTED,PASS,FAIL,INVALID };
 struct LEDGER {
  RESULT result[PROOFING]{};
  constexpr bool qualified() const noexcept {
   for(unsigned i=0;i<PROOFING;++i)
    if(result[i]!=RESULT::PASS)return false;
   return true;
  }
 };
 constexpr bool SCHEDULE_COVERAGE() noexcept {
  unsigned cursor=0,shifts=0;
  while(cursor<PROOFING){
   const auto w=TRIM(cursor,CAPACITY);
   if(!w.count||w.count>CAPACITY)return false;
   for(unsigned i=0;i<w.count;++i)
    if(FIXTURE_FOR(w.begin+i).id!=cursor+i+1)return false;
   cursor+=w.count;++shifts;
  }
  return cursor==PROOFING&&shifts==SHIFTS;
 }
 static_assert(PROOFING==82&&SHIFTS==17);
 static_assert(TRIM(80,5).count==2&&TRIM(0,99).count==5);
 static_assert(TRIM(82,5).count==0&&TRIM(0,0).count==0);
 static_assert(FIXTURE_FOR(80).fault==9&&FIXTURE_FOR(80).phase==9);
 static_assert(FIXTURE_FOR(81).composite&&!FIXTURE_FOR(82).valid);
 static_assert(SCHEDULE_COVERAGE());
 static_assert(!LEDGER{}.qualified());
}
}
