// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_R01.hpp"
#include "../GLONASS_UNICORN_HAODA.hpp"
namespace SWE::sociology::CRADLE_R02 {
namespace R=CRADLE_R01;
namespace H=GLONASS::UNICORN::HAODA;
using I=long long;
using U=H::U;
// R01 is frozen. R02 supplemental model, not physiology or structural analysis.
// Fixed pair 60/120 BPM at reset; correction is signed 3:9 of ALIGATOR
// incremental phase, not a retroactive rescaling of accumulated phase.
struct Pair final {
 I crocodile{},aligator{};
 int base_bpm=60,correction=1;
};
struct State final {
 R::State eye{};
 Pair rhythm{};
 int horizon=0,care=0,rejuvenation=0,motum=0,nub=0,fold=0;
};
constexpr bool phase_valid(I p) noexcept {return p>=-1000000000LL&&p<=1000000000LL;}
constexpr bool valid(State s) noexcept {
 return R::valid(s.eye)&&phase_valid(s.rhythm.crocodile)&&phase_valid(s.rhythm.aligator)&&
 R::in(s.rhythm.base_bpm,1,120)&&R::in(s.rhythm.correction,-1,1)&&
 R::in(s.horizon,-12,12)&&R::in(s.care,0,100)&&R::in(s.rejuvenation,0,100)&&
 R::in(s.motum,0,100)&&R::in(s.nub,0,100)&&R::in(s.fold,0,100);
}
struct Step final {State state{};bool valid{};};
constexpr Step tick(State s,int ms) noexcept {
 if(!valid(s)||!R::in(ms,-1000,1000))return {};
 const I a=I(12)*s.rhythm.base_bpm*ms;
 s.rhythm.aligator+=a;
 s.rhythm.crocodile+=a/2+s.rhythm.correction*(a/3);
 return valid(s)?Step{s,true}:Step{};
}
constexpr int orientation(I p) noexcept {
 return phase_valid(p)?int((p%360000+360000)%360000):-1;
}
constexpr R::Rational passage(int z) noexcept {
 if(!R::in(z,-360,360))return {};
 return z<=180?R::Rational{I(z)+540,720}:R::Rational{I(z),180};
}
enum class Argon:unsigned {unknown,high_reference};
constexpr Argon argon(int z) noexcept {
 return z==-200||z==200?Argon::high_reference:Argon::unknown;
}
// R02 -200 perseverance augments, never reinterprets R01 expression.
constexpr bool perseverance(int z) noexcept {return z==-200;}
constexpr R::Rational radius_fraction(State s) noexcept {
 return valid(s)?R::Rational{100-s.nub,100}:R::Rational{};
}
// Explicit positional page schema, no struct byte copies, no padding dependency.
// Signed values offset by 1e9 before unsigned storage. All fields fit exactly.
// This is a logical word page, not a byte-order or authenticated wire contract.
inline constexpr U schema=0x435241444C450002ULL, bias=1000000000ULL;
inline constexpr unsigned fields=22;
constexpr U encode(I v) noexcept {return U(v+I(bias));}
constexpr I decode(U v) noexcept {return I(v)-I(bias);}
constexpr bool pack(State s,H::PAGE& out) noexcept {
 if(!valid(s))return false;
 const auto e=s.eye;const auto p=s.rhythm;
 const I values[fields]={e.x,e.y,e.z,e.zcline,e.q,e.y9,e.muscle,e.convergence,
 e.upper,e.lower,e.pupil_tenths_mm,e.age,p.crocodile,p.aligator,p.base_bpm,
 p.correction,s.horizon,s.care,s.rejuvenation,s.motum,s.nub,s.fold};
 H::PAGE page{};page.word[0]=schema;page.word[1]=fields;
 for(unsigned i=0;i<fields;++i)page.word[i+2]=encode(values[i]);
 out=page;return true;
}
constexpr bool unpack(const H::PAGE& p,State& out) noexcept {
 if(p.word[0]!=schema||p.word[1]!=fields)return false;
 for(unsigned i=2;i<fields+2;++i)if(p.word[i]>2*bias)return false;
 for(unsigned i=fields+2;i<H::WORDS;++i)if(p.word[i])return false;
 I v[fields]{};for(unsigned i=0;i<fields;++i)v[i]=decode(p.word[i+2]);
 State s{};s.eye={int(v[0]),int(v[1]),int(v[2]),int(v[3]),int(v[4]),int(v[5]),
 int(v[6]),int(v[7]),int(v[8]),int(v[9]),int(v[10]),int(v[11])};
 s.rhythm={v[12],v[13],int(v[14]),int(v[15])};
 s.horizon=int(v[16]);s.care=int(v[17]);s.rejuvenation=int(v[18]);
 s.motum=int(v[19]);s.nub=int(v[20]);s.fold=int(v[21]);
 if(!valid(s))return false;
 out=s;return true;
}
constexpr bool equal(State a,State b) noexcept {
 H::PAGE p{},q{};return pack(a,p)&&pack(b,q)&&H::equal(p,q);
}
// Caller supplies route and monotonically increasing revisions.
// Full state reversibility includes nub/fold and phase; parity is not authentication.
constexpr bool roundtrip(State a,State b,H::ID first,H::ID second,H::ID third) noexcept {
 H::PAGE p{},q{},r{},s{};H::DIFF delta{};State witness{};
 return pack(a,p)&&pack(b,q)&&H::compare(first,second,p,q,delta)&&
 H::inflate(first,second,p,delta,r)&&H::equal(q,r)&&unpack(r,witness)&&equal(b,witness)&&
 H::compare(second,third,r,p,delta)&&H::inflate(second,third,r,delta,s)&&
 H::equal(p,s)&&unpack(s,witness)&&equal(a,witness);
}
constexpr bool example() noexcept {
 State s{};auto p=tick(s,1000);
 if(!p.valid||p.state.rhythm.crocodile!=600000||p.state.rhythm.aligator!=720000)return false;
 auto q=tick(p.state,-1000);if(!q.valid||!equal(s,q.state))return false;
 p.state.nub=100;p.state.fold=100;p.state.eye.zcline=-200;
 return radius_fraction(p.state).numerator==0&&orientation(p.state.rhythm.crocodile)==240000&&
 roundtrip(s,p.state,{454,1},{454,2},{454,3});
}
static_assert(example());
static_assert(passage(-200).numerator==340&&passage(200).numerator==200);
static_assert(argon(-200)==argon(200)&&perseverance(-200));
static_assert(sizeof(H::PAGE)==4096);
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
