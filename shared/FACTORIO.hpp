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
}
