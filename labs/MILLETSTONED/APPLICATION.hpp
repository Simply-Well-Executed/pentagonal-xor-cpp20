#pragma once
// SPDX-License-Identifier: 0BSD
#include "CALCI.hpp"
#include "CALCU.hpp"
#include "CROSS_HASH.hpp"
#include "DASH_BOTCH.hpp"
#include "AQUAPHORE.hpp"
#include "ECOLOGY.hpp"
namespace milletstoned {
constexpr bool application(Point sun,Point earth,Point moon,long long& distance_squared) {
 Point e{},m{}; if(!zed(sun,earth,moon,e,m)) return false;
 long long primary=0,independent=0;
 if(!calci(sun,earth,moon,primary)||!calcu(sun,moon,independent)) return false;
 if(primary!=independent) return false;
 distance_squared=primary; return true;
}
}
