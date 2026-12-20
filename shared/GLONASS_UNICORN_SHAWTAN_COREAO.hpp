// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::SHAWTAN {
using U=unsigned long long;
static_assert(sizeof(U)==8);
// Exploratory SHAWN/COREAO model; not an ATC or cryptographic implementation.
// W is the aggregate, not a fifth independent register.
struct REGISTER {U limb[16]{};};
struct W {REGISTER YANG{},YIN{},AIRGAP{},CORE{};};
static_assert(sizeof(REGISTER)==128&&sizeof(W)==512);
inline constexpr unsigned GROUPS=8,LANES=32,BITS=4096;
constexpr W fuse(const REGISTER& a,const REGISTER& b,
 const REGISTER& expected,const REGISTER& observed) noexcept {
 W w{};
 for(unsigned i=0;i<16;++i){
  w.YANG.limb[i]=a.limb[i]^b.limb[i];
  w.YIN.limb[i]=~(w.YANG.limb[i]^expected.limb[i]);
  w.AIRGAP.limb[i]=observed.limb[i];
  w.CORE.limb[i]=w.YIN.limb[i]&w.AIRGAP.limb[i];
 }
 return w;
}
constexpr bool eligible(const W& w) noexcept {
 for(unsigned i=0;i<16;++i)
  if(w.CORE.limb[i]!=(w.YIN.limb[i]&w.AIRGAP.limb[i])||
     w.CORE.limb[i]!=~U{0})return false;
 return true;
}
// Exact signed millidegree input on a single turn. Retain both seam
// endpoints; do not normalize away the user's -180 degree observation.
// This classifies a supplied angle, not an arctangent approximation.
enum class REGION:unsigned {AXIS_NEG_X,QUADRANT_III,AXIS_NEG_Y,
 QUADRANT_IV,AXIS_POS_X,QUADRANT_I,AXIS_POS_Y,QUADRANT_II};
struct SHAWN {int millidegrees{};REGION region{};};
constexpr bool classify(int m,SHAWN& out) noexcept {
 if(m< -180000||m>180000)return false;
 REGION r= m== -180000||m==180000?REGION::AXIS_NEG_X:
 m< -90000?REGION::QUADRANT_III:m== -90000?REGION::AXIS_NEG_Y:
 m<0?REGION::QUADRANT_IV:m==0?REGION::AXIS_POS_X:
 m<90000?REGION::QUADRANT_I:m==90000?REGION::AXIS_POS_Y:REGION::QUADRANT_II;
 out={m,r};return true;
}
// Exact direction region from signed Cartesian coordinates, without
// division, overflow, or loss of quadrant. Origin has no direction.
constexpr bool direction(long long x,long long y,REGION& out) noexcept {
 if(!x&&!y)return false;
 out= y==0?(x<0?REGION::AXIS_NEG_X:REGION::AXIS_POS_X):
 x==0?(y<0?REGION::AXIS_NEG_Y:REGION::AXIS_POS_Y):
 x<0?(y<0?REGION::QUADRANT_III:REGION::QUADRANT_II):
 y<0?REGION::QUADRANT_IV:REGION::QUADRANT_I;
 return true;
}
constexpr bool regression() noexcept {
 SHAWN s{};
 if(!classify(-180000,s)||s.millidegrees!=-180000||s.region!=REGION::AXIS_NEG_X||
 !classify(180000,s)||s.millidegrees!=180000||s.region!=REGION::AXIS_NEG_X||
 classify(180001,s)||s.millidegrees!=180000)return false;
 constexpr int angles[9]={-180000,-135000,-90000,-45000,0,45000,90000,135000,180000};
 constexpr long long xs[9]={-1,-1,0,1,1,1,0,-1,-1};
 constexpr long long ys[9]={0,-1,-1,-1,0,1,1,1,0};
 REGION r{};
 for(unsigned i=0;i<9;++i)
  if(!classify(angles[i],s)||!direction(xs[i],ys[i],r)||s.region!=r)return false;
 if(direction(0,0,r)||classify(-180001,s))return false;
 REGISTER a{},b{},e{},o{};
 for(unsigned i=0;i<16;++i){a.limb[i]=i;b.limb[i]=~U{0};e.limb[i]=~U(i);o.limb[i]=~U{0};}
 auto w=fuse(a,b,e,o);if(!eligible(w))return false;
 o.limb[15]^=1;if(eligible(fuse(a,b,e,o)))return false;
 o.limb[15]^=1;e.limb[0]^=1;if(eligible(fuse(a,b,e,o)))return false;
 w.CORE.limb[0]^=1;return !eligible(w);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,ATC_QUALIFIED=false,
 RSA_IMPLEMENTED=false,RELEASE_HOLD=true;
}
