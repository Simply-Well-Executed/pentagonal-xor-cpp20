// SPDX-License-Identifier: 0BSD
#include "../shared/ALONZ_ROOM.hpp"
#include "../shared/APEX_CRYSTAL.hpp"
namespace {
using namespace SWE::ALONZ_ROOM;
constexpr STRATIFIAR initial{};
static_assert(PARENT(ACTIVITY::YO_YO)==GROUP::PLAY);
static_assert(PARENT(ACTIVITY::BOOK)==GROUP::PLAY);
static_assert(PARENT(ACTIVITY::TABLET)==GROUP::PLAY);
static_assert(PARENT(ACTIVITY::WATER)==GROUP::EAT);
static_assert(PARENT(ACTIVITY::RANDOM_FOOD)==GROUP::EAT);
static_assert(PARENT(ACTIVITY::MANGO)==GROUP::EAT);
static_assert(OPEN(initial,GROUP::EAT).activity==ACTIVITY::REST);
static_assert(CHOOSE(initial,ACTIVITY::MANGO).activity==ACTIVITY::REST);
constexpr auto y=CHOOSE(initial,ACTIVITY::YO_YO);
static_assert(HELD(y)==ITEM::YO_YO && !STORED(y,ITEM::YO_YO));
static_assert(CHOOSE(y,ACTIVITY::YO_YO).yo_yo.pose==LAB::POSE::RETURN);
constexpr auto b=CHOOSE(y,ACTIVITY::BOOK);
static_assert(HELD(b)==ITEM::BOOK && STORED(b,ITEM::YO_YO) && b.nightstand.lamp_on);
static_assert(CHOOSE(b,ACTIVITY::TABLET).activity==ACTIVITY::TABLET);
constexpr auto e=OPEN(b,GROUP::EAT);
static_assert(e.activity==ACTIVITY::BOOK);
static_assert(CHOOSE(e,ACTIVITY::WATER).activity==ACTIVITY::WATER);
static_assert(CHOOSE(e,ACTIVITY::MANGO).activity==ACTIVITY::MANGO);
static_assert(CHOOSE(e,ACTIVITY::RANDOM_FOOD).activity==ACTIVITY::BOOK);
constexpr auto f=CHOOSE(e,ACTIVITY::RANDOM_FOOD,FOOD::APPLE);
static_assert(f.activity==ACTIVITY::RANDOM_FOOD && f.food==FOOD::APPLE);
constexpr auto s=CHOOSE(y,ACTIVITY::SLEEP);
static_assert(HELD(s)==ITEM::NONE && STORED(s,ITEM::YO_YO));
static_assert(STORED(s,ITEM::BOOK) && STORED(s,ITEM::TABLET));
static_assert(s.group==GROUP::NONE && !s.nightstand.lamp_on);
static_assert(s.yo_yo.pose==LAB::POSE::REST);
static_assert(CHOOSE(s,ACTIVITY::REST).activity==ACTIVITY::SLEEP);
static_assert(CHOOSE(s,ACTIVITY::YO_YO).activity==ACTIVITY::SLEEP);
static_assert(OPEN(s,GROUP::PLAY).group==GROUP::NONE);
static_assert(!LAMP(s,true).nightstand.lamp_on);
static_assert(WAKE(s).activity==ACTIVITY::REST && HELD(WAKE(s))==ITEM::NONE);
static_assert(CHOOSE(WAKE(s),ACTIVITY::YO_YO).activity==ACTIVITY::REST);
static_assert(CHOOSE(OPEN(WAKE(s),GROUP::PLAY),ACTIVITY::YO_YO).activity==ACTIVITY::YO_YO);
constexpr bool unavailable() noexcept {
    auto a=initial;
    a.nightstand.book=false;
    return CHOOSE(a,ACTIVITY::BOOK).activity==ACTIVITY::REST;
}
static_assert(unavailable());
using Roof=SWE::psychology::roof::ROOF<int,int,int,int>;
namespace Rig=SWE::PHYSICS_LAB::ALONZ;
constexpr auto rig=Rig::SOLVE(Rig::REFERENCE,{});
constexpr auto p=PROJECT(SWE::COMPOSE_SELF(1,2,3,4),Roof{1,2,3,4,45},rig);
static_assert(p.self.left.left==1 && p.self.right.right==4);
static_assert(p.roof.axis==45 && Rig::VERIFY(p.alonz));
static_assert(JUNGIAN_ROOF_DISPLAY==HAIR::LAVENDER && PROP_SIDE==LAB::VIEW_SIDE::LEFT);
}
int main(){return 0;}
