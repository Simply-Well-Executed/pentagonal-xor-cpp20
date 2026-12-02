// SPDX-License-Identifier: 0BSD
#include "../shared/TOGETHERNESS.hpp"
namespace T=TOGETHERNESS;
using S=REASONABLE::STATUS;
constexpr T::OBSERVATION original{1,0,11,100,{true,true,false,true,true,true}};
constexpr T::OBSERVATION addition{2,1,12,101,{true,true,true,true,true,true}};
constexpr auto recovered=T::APPEND(original,addition);
static_assert(recovered.linked && recovered.result==S::VALID);
static_assert(recovered.original_status==S::PSYCHOTIC);
static_assert(!recovered.original.axes.LOGICAL_INTEGRITY);
static_assert(recovered.original.record==1 && recovered.addition.predecessor==1);
static_assert(T::APPEND(original,original).result==S::HOLD);
static_assert(T::APPEND(original,{2,1,11,101,addition.axes}).result==S::HOLD);
static_assert(T::APPEND(original,{2,9,12,101,addition.axes}).result==S::HOLD);
static_assert(T::APPEND(original,{2,1,12,99,addition.axes}).result==S::HOLD);
static_assert(T::APPEND(original,{2,1,12,101,{false,true,true,true,true,true}}).result==S::HOLD);
static_assert(T::APPEND(original,{2,1,12,101,original.axes}).result==S::PSYCHOTIC);
namespace R=REEL_POLITIQUE;
constexpr T::POLITICAL_OBSERVATION future{3,0,21,100,{R::CHAMBER::SENATE,R::CLAIM::OBSERVATION,101,true,true,true,true}};
constexpr T::POLITICAL_OBSERVATION observed{4,3,22,102,{R::CHAMBER::SENATE,R::CLAIM::OBSERVATION,101,true,true,true,true}};
constexpr auto political=T::APPEND(future,observed);
static_assert(political.original_route==R::ROUTE::DEADHOLE && political.result==R::ROUTE::VALID);
static_assert(political.original.present==100 && political.addition.present==102);
static_assert(T::APPEND(future,future).result==R::ROUTE::HOLD);
int main(){return recovered.linked && political.linked?0:1;}
