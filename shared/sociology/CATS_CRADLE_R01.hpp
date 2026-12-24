// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::sociology::CRADLE_R01 {
using I=long long;
static_assert(sizeof(I)==8);
constexpr bool in(int v,int lo,int hi) noexcept {return v>=lo&&v<=hi;}
struct State final {
    int x=0,y=0,z=0,zcline=180,q=-15,y9=90,muscle=100;
    int convergence=0,upper=0,lower=0,pupil_tenths_mm=40,age=60;
};
constexpr bool valid(State s) noexcept {
    return in(s.x,-100,100)&&in(s.y,-100,100)&&in(s.z,-3600,3600)&&
        in(s.zcline,-360,360)&&in(s.q,-360,360)&&in(s.y9,0,100)&&
        in(s.muscle,-25,995382)&&in(s.convergence,0,100)&&in(s.upper,0,100)&&
        in(s.lower,0,100)&&in(s.pupil_tenths_mm,20,80)&&in(s.age,18,120);
}
enum class Expression:unsigned {unclassified,fury,magenta,pink_crest,resting,happy,peak};
constexpr Expression expression(int zcline) noexcept {
    switch(zcline) {
    case -360:return Expression::fury;case -117:return Expression::magenta;
    case 133:return Expression::pink_crest;case 180:return Expression::resting;
    case 200:return Expression::happy;case 360:return Expression::peak;
    default:return Expression::unclassified;
    }
}
struct Winding final {int turns{},remainder{},orientation{};bool valid{};};
constexpr Winding winding(int z) noexcept {
    if(!in(z,-3600,3600))return {};
    return {z/360,z%360,(z%360+360)%360,true};
}
struct Step final {State state{};bool valid{};};
constexpr Step peel(State s,int direction) noexcept {
    if(!valid(s)||(direction!=1&&direction!=-1))return {};
    const int next=s.z+360*direction;
    if(!in(next,-3600,3600))return {};
    s.z=next;return {s,true};
}
constexpr int relative_rest(State s) noexcept {return valid(s)?s.zcline-180:0;}
constexpr Step mirror(State s) noexcept {
    if(!valid(s))return {};
    s.x=-s.x;return {s,true};
}
constexpr bool equal(State a,State b) noexcept {
    return a.x==b.x&&a.y==b.y&&a.z==b.z&&a.zcline==b.zcline&&a.q==b.q&&
        a.y9==b.y9&&a.muscle==b.muscle&&a.convergence==b.convergence&&
        a.upper==b.upper&&a.lower==b.lower&&a.pupil_tenths_mm==b.pupil_tenths_mm&&a.age==b.age;
}
// Proposed exact bounded display gain, R01 replaces the exploratory log renderer.
// Positive command m: (m/(m+1000))/(995382/(995382+1000)).
// Negative command m: m/100. This is not an anatomical shortening ratio.
struct Rational final {I numerator{},denominator{};};
constexpr Rational gain(int m) noexcept {
    if(!in(m,-25,995382))return {};
    if(m<0)return {m,100};
    return {I(m)*996382,I(995382)*(I(m)+1000)};
}
// Rhythm command: phase in millidegrees, signed tick delta in milliseconds.
// 360000 millidegrees per beat, 60000 ms/min => delta = 6*bpm*ms.
// Bounded signed accumulation and Euclidean display orientation are independent.
struct Rhythm final {I phase{};int bpm=60;};
constexpr bool valid(Rhythm r) noexcept {
    return r.phase>=-1000000000LL&&r.phase<=1000000000LL&&in(r.bpm,1,240);
}
struct RhythmStep final {Rhythm state{};bool valid{};};
constexpr RhythmStep tick(Rhythm r,int ms) noexcept {
    if(!valid(r)||!in(ms,-1000,1000))return {};
    r.phase+=I(6)*r.bpm*ms;
    return valid(r)?RhythmStep{r,true}:RhythmStep{};
}
constexpr int rhythm_orientation(Rhythm r) noexcept {
    return valid(r)?int((r.phase%360000+360000)%360000):0;
}
// Aggregate witness only; named ballot custody is separate.
struct Ballots final {unsigned yes{},no{},abstain{},non_voting{};};
inline constexpr Ballots recorded{123,52,8,10};
constexpr bool valid(Ballots b) noexcept {
    return b.yes<=193&&b.no<=193&&b.abstain<=193&&b.non_voting<=193&&
        b.yes+b.no+b.abstain+b.non_voting==193;
}
constexpr Ballots complement(Ballots b) noexcept {return {b.no,b.yes,b.abstain,b.non_voting};}
constexpr Rational variance(Ballots b) noexcept {
    if(!valid(b)||!(b.yes+b.no))return {};
    const I n=I(b.yes)+b.no;return {I(b.yes)*b.no,n*n};
}
constexpr bool two_thirds(Ballots b) noexcept {
    return valid(b)&&b.yes+b.no&&3*b.yes>=2*(b.yes+b.no);
}
static_assert(valid(State{}));
static_assert(expression(-360)!=expression(360));
static_assert(expression(179)==Expression::unclassified);
static_assert(relative_rest(State{})==0);
static_assert(winding(-721).turns==-2&&winding(-721).remainder==-1&&winding(-721).orientation==359);
static_assert(winding(721).orientation==1);
static_assert(equal(peel(peel(State{},1).state,-1).state,State{}));
static_assert(gain(995382).numerator==gain(995382).denominator&&gain(-25).numerator==-25);
static_assert(tick({0,60},1000).state.phase==360000);
static_assert(rhythm_orientation(tick({0,60},-1).state)==359640);
static_assert(variance(recorded).numerator==6396&&variance(recorded).denominator==30625);
static_assert(variance(complement(recorded)).numerator==6396);
static_assert(two_thirds(recorded)&&!two_thirds(complement(recorded)));
inline constexpr bool PROJECTION_AUTHORIZED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
