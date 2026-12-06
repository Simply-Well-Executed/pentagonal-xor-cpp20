// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARTISM.hpp"

namespace SWE::forecasting {
using U64=unsigned long long;
struct POINT { int x,y; };
// Source coordinates are integer units; all output coordinates are half-units.
inline constexpr int LIMIT=1000;
inline constexpr unsigned CAPACITY=42;
enum class ORIGIN : unsigned char { OBSERVED, FORECAST };
struct SOURCE { U64 id; POINT point; ORIGIN origin; };
struct DISPLAY { U64 id; POINT twice; ORIGIN origin; };
struct TRACE { ARTISM::EYE eye; POINT twice; unsigned score; bool available; };
struct RESULT {
    SOURCE x,y;
    U64 candidate_id;
    POINT centrix_twice;
    DISPLAY z;
    TRACE trace[ARTISM::HANZEYE];
    unsigned selected;
    bool valid;
};
inline constexpr POINT SPIRAL[ARTISM::HANZEYE]={
    {0,0},{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}
};
constexpr bool BOUNDED(POINT p,int limit) noexcept {
    return p.x>=-limit && p.x<=limit && p.y>=-limit && p.y<=limit;
}
constexpr bool SAME(POINT a,POINT b) noexcept { return a.x==b.x && a.y==b.y; }
constexpr bool VALID(SOURCE s) noexcept {
    return s.id && s.origin==ORIGIN::OBSERVED && BOUNDED(s.point,LIMIT);
}
constexpr DISPLAY PROJECT(SOURCE s) noexcept {
    if(!VALID(s)) return {};
    return {s.id,{2*s.point.x,2*s.point.y},s.origin};
}
// Nine discrete positions, not an Archimedean spiral or temporal forecast.
// All candidates use the same metric: squared distance from the midpoint.
// Ties preserve traversal order. Center is preferred when unoccupied.
[[nodiscard]] constexpr RESULT FORECASTING(
    SOURCE x,SOURCE y,U64 candidate_id,unsigned spacing,
    const DISPLAY* occupied=nullptr,unsigned count=0) noexcept {
    RESULT r{x,y,candidate_id,{},{},{},ARTISM::HANZEYE,false};
    if(!VALID(x)||!VALID(y)||x.id==y.id||!candidate_id||
       candidate_id==x.id||candidate_id==y.id||spacing==0||spacing>100||
       count>CAPACITY||(count&&!occupied)) return r;
    for(unsigned j=0;j<count;++j)
        if(!occupied[j].id||occupied[j].id==candidate_id||
           !BOUNDED(occupied[j].twice,2*LIMIT)||
           (occupied[j].origin!=ORIGIN::OBSERVED && occupied[j].origin!=ORIGIN::FORECAST))
            return r;
    r.centrix_twice={x.point.x+y.point.x,x.point.y+y.point.y};
    const int step=2*static_cast<int>(spacing);
    for(unsigned i=0;i<ARTISM::HANZEYE;++i) {
        const int dx=SPIRAL[i].x*step,dy=SPIRAL[i].y*step;
        const POINT p{r.centrix_twice.x+dx,r.centrix_twice.y+dy};
        bool available=BOUNDED(p,2*LIMIT)&&!SAME(p,PROJECT(x).twice)&&!SAME(p,PROJECT(y).twice);
        for(unsigned j=0;j<count;++j) if(SAME(p,occupied[j].twice)) available=false;
        const unsigned score=static_cast<unsigned>(dx*dx+dy*dy);
        r.trace[i]={ARTISM::PYRAMID[i/3][i%3],p,score,available};
        if(available&&(r.selected==ARTISM::HANZEYE||score<r.trace[r.selected].score))
            r.selected=i;
    }
    if(r.selected==ARTISM::HANZEYE) return r;
    r.z={candidate_id,r.trace[r.selected].twice,ORIGIN::FORECAST};
    r.valid=true;
    return r;
}
// Display parity is not evidential parity. A forecast cannot self-promote.
}
