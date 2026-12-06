// SPDX-License-Identifier: 0BSD
#pragma once
#include "BATCHING.hpp"
namespace SWE::MANUFACTURING {
namespace L=BATCHING::LOT;
using U=unsigned long long;
inline constexpr char SERIALIZED[]="MANUFACTURING/9:9:9:9|STATION>SHIFT:LINE:BATCH";
inline constexpr const char* SOURCES[]{
"https://da.wikipedia.org/wiki/Produktion",
"https://da.wikipedia.org/wiki/Industri",
"https://da.wikipedia.org/wiki/Lean",
"https://da.wikipedia.org/wiki/Samleb%C3%A5nd",
"https://da.wikipedia.org/wiki/Logistik",
"https://da.wikipedia.org/wiki/Kvalitetsstyring",
"https://da.wikipedia.org/wiki/Kanban",
"https://da.wikipedia.org/wiki/Arbejdsmilj%C3%B8",
"https://publications.lib.chalmers.se/records/fulltext/214145/214145.pdf"
};
inline constexpr const char* TOPOLOGY[4][9]{
{"SITE","STATION","LINE","EQUIPMENT","LAYOUT","MATERIAL","BUFFER","TRANSPORT","UTILITIES"},
{"CALENDAR","SHIFT","HANDOFF","STAFFING","PACE","CAPACITY","DOWNTIME","RECOVERY","SCHEDULE"},
{"ORDER","BATCH","ROUTE","OPERATION","INPUT","PROCESS","OUTPUT","REWORK","RETAIN"},
{"IDENTITY","TRACEABILITY","MEASUREMENT","INSPECTION","DEVIATION","SAFETY","RECONCILIATION","REVIEW","DISPOSITION"}
};
struct COORDINATE { U station; L::COORDINATE batch; };
struct KEY { U station; unsigned batch_id; bool valid; };
constexpr KEY ENCODE(COORDINATE c) noexcept {
 auto id=L::ID(c.batch);return {c.station,id,c.station!=0&&id!=0};
}
struct LOCATION { COORDINATE coordinate; bool valid; };
constexpr LOCATION DECODE(KEY k) noexcept {
 auto b=L::LOCATE(k.batch_id);return {{k.station,b.coordinate},k.valid&&k.station!=0&&b.valid};
}
constexpr bool ROUNDTRIP() noexcept {
 for(unsigned i=1;i<=L::CAPACITY;++i){
 auto b=L::LOCATE(i);auto k=ENCODE({7,b.coordinate});auto r=DECODE(k);
 if(!r.valid||r.coordinate.station!=7||L::ID(r.coordinate.batch)!=i)return false;
 }return true;
}
static_assert(ROUNDTRIP());
static_assert(!ENCODE({0,{0,0,0}}).valid);
static_assert(ENCODE({1,{2,8,35}}).batch_id==972);
static_assert(ENCODE({2,{2,8,35}}).batch_id==972);
inline constexpr unsigned DAILY_BATCH_CAPACITY=L::CAPACITY;
inline constexpr bool STATION_VISIT_IS_NEW_BATCH=false;
inline constexpr bool SOURCE_QUALIFICATION_COMPLETE=false;
inline constexpr bool GMP_RELEASE_AUTHORIZED=false;
}
