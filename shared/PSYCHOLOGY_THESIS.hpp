/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "JUNGIAN_ROOF.hpp"
#include "STANDARD.hpp"
namespace SWE::psychology {
using INTEGER=signed int;
using WIDE=signed long long;
inline constexpr INTEGER MAXIMUM_RADIUS=10000;
inline constexpr INTEGER PENTA=5;
inline constexpr INTEGER REALS_PER_REEL=25;
template<class T> using SUPERIGO=T;
template<class T> constexpr bool WITHIN(T v,T lo,T hi) noexcept {return lo<=v&&v<=hi;}
constexpr bool VALID_RADIUS(INTEGER r) noexcept {return WITHIN(r,0,MAXIMUM_RADIUS);}
struct STATE final {INTEGER size=0;constexpr bool VALID()const noexcept{return VALID_RADIUS(size);}};
struct ORIENTATION final {
    INTEGER yaw=0,pitch=0,roll=0;
    constexpr bool VALID()const noexcept{return WITHIN(yaw,0,359)&&WITHIN(pitch,0,359)&&WITHIN(roll,0,359);}
};
struct POSITION final {
    INTEGER x=0,y=0,z=0;
    constexpr bool VALID()const noexcept{return WITHIN(x,-10000,10000)&&WITHIN(y,-10000,10000)&&WITHIN(z,-10000,10000);}
};
template<class EGO,class SUPEREGO,class SELF> struct HUMANITY final {EGO egotistical;SUPEREGO conscience;SELF id;};
template<class C,class P,class U> struct ICEBERG final {C conscious;P preconscious;U unconscious;};
template<class C,class P,class U> struct JUNGIAN final {C conscious;P personal;U collective;};
template<class L,class C,class R> struct THAILONZ final {L left;C center;R right;};
template<class P,class C> struct DISSIDENCE final {P logic;C counterlogic;};
using roof::ROOF;
using roof::DUTCH_FOLD;
using roof::ROTATE;
// Kinematic proxy, not a dynamic gyroscope or constitutive pressure law.
struct GYROZLINE final {
    ORIENTATION orientation{};
    POSITION center{};
    INTEGER radius=0,pressure=0;
    constexpr bool VALID()const noexcept{return orientation.VALID()&&center.VALID()&&VALID_RADIUS(radius)&&VALID_RADIUS(pressure);}
    constexpr bool DRIVE(INTEGER y,INTEGER p,INTEGER r) noexcept {
        if(!VALID())return false;
        orientation={ROTATE(orientation.yaw,y),ROTATE(orientation.pitch,p),ROTATE(orientation.roll,r)};
        return true;
    }
    constexpr bool INFLATE(INTEGER d)noexcept {if(!VALID()||d<0||d>MAXIMUM_RADIUS-radius)return false;radius+=d;return true;}
    constexpr bool DEFLATE(INTEGER d)noexcept {if(!VALID()||d<0||d>radius)return false;radius-=d;return true;}
    constexpr bool PRESSURIZE(INTEGER d)noexcept {if(!VALID()||d<0||d>MAXIMUM_RADIUS-pressure)return false;pressure+=d;return true;}
    constexpr bool DEPRESSURIZE(INTEGER d)noexcept {if(!VALID()||d<0||d>pressure)return false;pressure-=d;return true;}
};
using GYROSCOPE=GYROZLINE;
struct SELF final {GYROSCOPE gyroscope;};
struct BALLOON final {
    STATE ego,superego,id;
    constexpr bool VALID()const noexcept{return ego.VALID()&&superego.VALID()&&id.VALID();}
    constexpr INTEGER MAXIMUM_EXTENT()const noexcept {
        INTEGER m=ego.size;if(superego.size>m)m=superego.size;if(id.size>m)m=id.size;return m;
    }
};
enum class GEOMETRIC_STATE:INTEGER {INVALID,INNER,CONTACT,RUPTURE};
struct BOUNDARY_RECEIPT final {WIDE distance_numerator_squared,radius_scaled_squared;GEOMETRIC_STATE state;};
constexpr BOUNDARY_RECEIPT PHYSICS(WIDE h,WIDE n,INTEGER radius)noexcept {
    if(!VALID_RADIUS(radius)||!WITHIN(h,-30100LL,30100LL)||(n!=1&&n!=5))return {0,0,GEOMETRIC_STATE::INVALID};
    const WIDE a=h*h,b=static_cast<WIDE>(radius)*radius*n;
    return {a,b,h<0||a<b?GEOMETRIC_STATE::RUPTURE:a==b?GEOMETRIC_STATE::CONTACT:GEOMETRIC_STATE::INNER};
}
struct RUPTURE_RECEIPT final {GYROSCOPE gyroscope;BOUNDARY_RECEIPT left,right,base;GEOMETRIC_STATE state;};
// Triangle extruded without z endcaps; geometric violation, not fracture.
constexpr RUPTURE_RECEIPT RUPTURE(const GYROSCOPE& s)noexcept {
    constexpr BOUNDARY_RECEIPT invalid{0,0,GEOMETRIC_STATE::INVALID};
    if(!s.VALID())return {s,invalid,invalid,invalid,GEOMETRIC_STATE::INVALID};
    const WIDE x=s.center.x,y=s.center.y;
    const auto l=PHYSICS(y+100-2*x,5,s.radius),r=PHYSICS(y+100+2*x,5,s.radius),b=PHYSICS(100-y,1,s.radius);
    auto state=GEOMETRIC_STATE::INNER;
    if(l.state==GEOMETRIC_STATE::INVALID||r.state==GEOMETRIC_STATE::INVALID||b.state==GEOMETRIC_STATE::INVALID)state=GEOMETRIC_STATE::INVALID;
    else if(l.state==GEOMETRIC_STATE::RUPTURE||r.state==GEOMETRIC_STATE::RUPTURE||b.state==GEOMETRIC_STATE::RUPTURE)state=GEOMETRIC_STATE::RUPTURE;
    else if(l.state==GEOMETRIC_STATE::CONTACT||r.state==GEOMETRIC_STATE::CONTACT||b.state==GEOMETRIC_STATE::CONTACT)state=GEOMETRIC_STATE::CONTACT;
    return {s,l,r,b,state};
}
template<class M,class E,class D,class I> struct DIALECTICAL_BEHAVIOR final {M mindfulness;E emotion_regulation;D distress_tolerance;I interpersonal_effectiveness;};
template<class A,class C> struct DIALECTICS final {A acceptance;C change;};
template<class T,class P> struct THEORY_VERSUS_PRACTICE final {T theory;P practice;};
template<class T,class F> constexpr auto RECONCILE(const T& t,F f){const T snapshot=t;return THEORY_VERSUS_PRACTICE{snapshot,f(snapshot)};}
template<class H,class R,class F,class J> struct JUNGIAN_HOUSE final {H humanity;R roof;SELF self;BALLOON balloon;DISSIDENCE<F,J> psychology;};
template<class S,class C> struct CORRECTION_RECEIPT final {S COUNTERLOGICAL;C EGRESSIVE;bool qualified;};
template<class S,class F,class V> constexpr auto CORRECTION(const S& s,F f,V v){const S original=s;const auto c=f(original);return CORRECTION_RECEIPT{original,c,v(original,c)};}
template<class S,class G> constexpr auto TWO_EZ(const S& s,G g){return g(s);}
template<class S,class E,class W> struct COACHING_RECEIPT final {S source;E encouragement;W demonstration;bool qualified;};
template<class S,class G,class D,class V> constexpr auto COACHING(const S& s,G g,D d,V v){const auto e=TWO_EZ(s,g);const auto w=d(s,e);return COACHING_RECEIPT{s,e,w,v(s,w)};}
template<class W,class A> struct REAL final {W witness;A PENNYWORTH;bool qualified;};
template<class P,class R> struct PENCE final {P provenance;R rights;bool independently_reviewed;};
template<class R> struct VISIONARY final {R REEL[PENTA][PENTA];bool ALONZJI;};
template<class R,class V> constexpr VISIONARY<R> ALONZJI(VISIONARY<R> s,V v){s.ALONZJI=true;for(INTEGER i=0;i<PENTA;++i)for(INTEGER j=0;j<PENTA;++j){auto& r=s.REEL[i][j];r.qualified=v(r.witness,r.PENNYWORTH,i,j);if(!r.qualified)s.ALONZJI=false;}return s;}
template<class V,class P> struct MILNING final {V visionary;P pence;INTEGER real_count;bool SHECKLE;};
template<class V,class P> constexpr auto SHECKLE(const V& v,const P& p){bool all=true;for(INTEGER i=0;i<PENTA;++i)for(INTEGER j=0;j<PENTA;++j)if(!v.REEL[i][j].qualified)all=false;return MILNING{v,p,REALS_PER_REEL,v.ALONZJI&&all&&p.independently_reviewed};}
static_assert(REALS_PER_REEL==PENTA*PENTA);
}
