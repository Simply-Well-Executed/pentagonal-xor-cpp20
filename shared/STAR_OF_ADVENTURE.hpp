// SPDX-License-Identifier: 0BSD
#pragma once
#include "STAR_STRATEGY.hpp"
namespace SWE::STAR_OF_ADVENTURE {
// Independently authored metadata. No third-party engine code or assets.
// Fictional game graphics and abstract software organization only.
inline constexpr char SERIALIZED[]="ADVENTURE|DOOM:9:9:9:9>MARIO:5:8:9:2>TRIBES2:9:9:9:9";
inline constexpr char PREVIOUS_NAMES[]="STAR_OF_SAVID>STAR_OF_ADVENTURE|QUAKE2/PING>QUAKE2/MARIO";
inline constexpr char PROVENANCE[]="shared/STAR_STRATEGY.hpp|d942e6c976834a5cd2da14d56c0c42a595db1173";
inline constexpr const char* SOURCES[]{
"https://github.com/id-Software/DOOM",
"https://reverseengineering.wiki/index.php/Software%3ADoom",
"https://github.com/id-software/quake-2",
"https://github.com/id-Software/quake2-rerelease-dll",
"https://torque3d.org/engine/",
"https://torque-3d.readthedocs.io/en/latest/script/network.html",
"https://docs.torque3d.org/getting-started/introduction/whats-the-torque3d-engine",
"https://docs.torque3d.org/for-programmers/scripting/torquescript/what-is-torquescript"
};
struct AXIS { const char* const* entry; unsigned count; };
namespace DOOM {
inline constexpr const char* A0[]{"VERTEX","EDGE","SECTOR","NODE","LEAF","BSP","PARTITION","PROJECTION","COORDINATE"};
inline constexpr const char* A1[]{"FRAME","VIEWPORT","PALETTE","TEXTURE","COLUMN","SPAN","LIGHT","BUFFER","DISPLAY"};
inline constexpr const char* A2[]{"CLOCK","TICK","EVENT","INPUT","OBJECT","PROPERTY","TRANSITION","SNAPSHOT","REPLAY"};
inline constexpr const char* A3[]{"ASSET","DIRECTORY","MEMORY","MODULE","INTERFACE","AUDIO","PLATFORM","VALIDATION","PROVENANCE"};
inline constexpr AXIS AXES[]{{A0,9},{A1,9},{A2,9},{A3,9}};
}
namespace MARIO {
inline constexpr const char* A0[]{"SOURCE","IDENTITY","EVENT","CLOCK","CONTEXT"};
inline constexpr const char* A1[]{"VECTOR","MATRIX","COORDINATE","ROTATION","PROJECTION","MODEL","TEXTURE","FRAME"};
inline constexpr const char* A2[]{"CLIENT","SERVER","OBJECT","SNAPSHOT","DELTA","SEQUENCE","BUFFER","TIMESTAMP","INTERFACE"};
inline constexpr const char* A3[]{"COMPARE","VALIDATE"};
inline constexpr AXIS AXES[]{{A0,5},{A1,8},{A2,9},{A3,2}};
}
namespace TRIBES2 {
inline constexpr const char* A0[]{"TERRAIN","SURFACE","SKY","WATER","LIGHT","REGION","OBJECT","MATERIAL","DETAIL"};
inline constexpr const char* A1[]{"CLIENT","SERVER","REPLICA","IDENTITY","SNAPSHOT","EVENT","SEQUENCE","CLOCK","CONSISTENCY"};
inline constexpr const char* A2[]{"ROLE","TASK","QUEUE","RESOURCE","DEPENDENCY","CAPACITY","HANDOFF","CONTINUITY","FEEDBACK"};
inline constexpr const char* A3[]{"SOURCE","ROUTE","WITNESS","MEASUREMENT","COMPARISON","UNCERTAINTY","VALIDATION","RECOVERY","REPORT"};
inline constexpr AXIS AXES[]{{A0,9},{A1,9},{A2,9},{A3,9}};
}
inline constexpr const char* MARIO_SOURCE="QUAKE2";
enum class VERTEX : unsigned char { MOBA, ONLINE_RPG, RTS, DOOM, MARIO, TRIBES2 };
inline constexpr VERTEX STAR[]{VERTEX::MOBA,VERTEX::ONLINE_RPG,VERTEX::RTS,VERTEX::DOOM,VERTEX::MARIO,VERTEX::TRIBES2};
inline constexpr unsigned TOTAL=96;
struct COORDINATE { unsigned model,axis,ordinal; };
struct RECORD { COORDINATE coordinate; const char* label; bool valid; };
constexpr const AXIS* MODEL(unsigned model) noexcept {
 return model==0?DOOM::AXES:model==1?MARIO::AXES:model==2?TRIBES2::AXES:nullptr;
}
constexpr RECORD LOOKUP(COORDINATE c) noexcept {
 auto a=MODEL(c.model);
 if(!a||c.axis>=4||c.ordinal>=a[c.axis].count)return {c,nullptr,false};
 return {c,a[c.axis].entry[c.ordinal],true};
}
constexpr unsigned ID(COORDINATE c) noexcept {
 if(!LOOKUP(c).valid)return 0;
 unsigned id=1+c.ordinal;
 for(unsigned m=0;m<=c.model;++m)for(unsigned a=0;a<(m==c.model?c.axis:4);++a)id+=MODEL(m)[a].count;
 return id;
}
constexpr RECORD LOCATE(unsigned id) noexcept {
 if(!id||id>TOTAL)return {{},nullptr,false};
 for(unsigned m=0;m<3;++m)for(unsigned a=0;a<4;++a){
  auto n=MODEL(m)[a].count;
  if(id<=n)return LOOKUP({m,a,id-1});
  id-=n;
 }
 return {{},nullptr,false};
}
constexpr bool CHECK() noexcept {
 unsigned count=0;
 for(unsigned m=0;m<3;++m)for(unsigned a=0;a<4;++a)count+=MODEL(m)[a].count;
 if(count!=TOTAL)return false;
 for(unsigned i=1;i<=TOTAL;++i){auto r=LOCATE(i);if(!r.valid||!r.label||!*r.label||ID(r.coordinate)!=i)return false;}
 return true;
}
static_assert(CHECK());
static_assert(ID({1,0,0})==37&&ID({2,0,0})==61);
static_assert(!LOCATE(97).valid&&!LOOKUP({1,3,2}).valid);
inline constexpr bool ENGINE_CODE_IMPORTED=false;
inline constexpr bool LIVE_NETWORK_IMPLEMENTED=false;
inline constexpr bool ENGINE_COMPATIBILITY_ESTABLISHED=false;
inline constexpr bool SOURCE_QUALIFICATION_COMPLETE=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
