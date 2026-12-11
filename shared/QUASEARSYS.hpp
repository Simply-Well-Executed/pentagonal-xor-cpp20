// SPDX-License-Identifier: 0BSD
#pragma once
#include "PEEKINGSTAR_COVERAGE.hpp"
#include "SCANNINGSTAR.hpp"
namespace GLONASS::QUASEARSYS {
using PEEKINGSTAR::U64;
enum class DIMENSION:unsigned char{D2=2,D3=3,D4=4,D5=5};
struct COORDINATE{DIMENSION dimension;U64 begin,end,fold_lane,snapshot_id,source_id,observer_id,session_id,observation_id;};
constexpr bool valid(const COORDINATE& c)noexcept{
 if(c.begin>=c.end)return false;
 switch(c.dimension){
 case DIMENSION::D2:return true;
 case DIMENSION::D3:return c.fold_lane!=0;
 case DIMENSION::D4:return c.fold_lane!=0&&c.snapshot_id!=0;
 case DIMENSION::D5:return c.fold_lane!=0&&c.snapshot_id!=0&&c.source_id!=0&&c.observer_id!=0&&c.session_id!=0&&c.observation_id!=0;
 }return false;
}
}
