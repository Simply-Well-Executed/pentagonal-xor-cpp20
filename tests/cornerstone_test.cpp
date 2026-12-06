// SPDX-License-Identifier: 0BSD
#include "../shared/CORNERSTONE.hpp"
namespace {
namespace C=SWE::cornerstone;
namespace Q=SWE::natural_reasons;
namespace D=SWE::directed_discovery;
constexpr C::COUNT cs{1,100,20,1000,C::DOMAIN::CS},ee{2,3,50,1000,C::DOMAIN::EE},stat{3,3,8,0,C::DOMAIN::STAT};
constexpr auto c=C::NINZA(cs,ee,stat);
static_assert(c.status==D::STATUS::PASS);
static_assert(c.vertex[0].value.numerator==5000&&c.vertex[0].value.denominator==1);
static_assert(c.vertex[1].value.numerator==60&&c.vertex[2].value.denominator==8);
static_assert(c.vertex[2].unit==C::UNIT::OBSERVATION_SHARE);
static_assert(C::NINZA(cs,cs,stat).status==D::STATUS::HOLD);
static_assert(!C::MEASURE({4,9,8,0,C::DOMAIN::STAT},C::DOMAIN::STAT).valid);
static_assert(!C::MEASURE({4,D::MAX,1,2,C::DOMAIN::CS},C::DOMAIN::CS).valid);
static_assert(!C::MEASURE({4,1,0,1,C::DOMAIN::EE},C::DOMAIN::EE).valid);
constexpr auto a=Q::ENTER({}, {10,1});
constexpr auto b=Q::ENTER(a.after,{11,2});
constexpr auto d=Q::DISPATCH(b.after,1,3);
static_assert(d.status==Q::RESULT::DISPATCHED&&d.moved[0].id==10&&d.after.waiting[0].id==11);
static_assert(d.before.size==2&&d.after.size==1);
static_assert(Q::ENTER(b.after,{10,3}).status==Q::RESULT::HOLD);
static_assert(Q::ENTER(b.after,{12,1}).status==Q::RESULT::HOLD);
static_assert(Q::EXIT(b.after,11,3).after.waiting[0].id==10);
static_assert(Q::EXIT(b.after,11,3).moved[0].id==11);
static_assert(Q::DISPATCH({},1,0).status==Q::RESULT::EMPTY);
constexpr bool full() noexcept {
    Q::QUEUE q{};
    for(unsigned i=0;i<Q::CAPACITY;++i)q=Q::ENTER(q,{i+1,i}).after;
    auto r=Q::ENTER(q,{100,100});
    return r.status==Q::RESULT::FULL&&r.before.size==r.after.size&&r.after.waiting[0].id==1;
}
static_assert(full());
static_assert(!Q::REVIEW_QUEUE().real_world_validated);
constexpr C::P::INPUT p{{C::P::MODE::SINGLE_WORKER,1,101,102,103},
    {{{1,2,100,10}},{{1,2,100,35}}},77,swe::deca_sigma::run(2.0),{301,302,303,true,true}};
static_assert(Q::BOND(C::BOND(p,cs,ee,stat),b.after).status==D::STATUS::PASS);
}
constexpr bool rainbone_cornerstone() noexcept {
    namespace C=SWE::cornerstone;
    namespace D=SWE::directed_discovery;
    auto q=C::CS_RESEARCH;
    q.lanes[0]={};
    q.lanes[3].finding=C::FINDING::CONTRADICTS;
    if(C::REVIEW(q)!=D::STATUS::CONFLICT)return false;
    constexpr auto invalid=static_cast<C::DOMAIN>(255);
    return !C::MEASURE({1,1,1,1,invalid},invalid).valid;
}
static_assert(rainbone_cornerstone());
int main(){return 0;}
