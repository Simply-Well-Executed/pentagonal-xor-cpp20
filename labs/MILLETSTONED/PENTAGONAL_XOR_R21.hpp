#pragma once
// SPDX-License-Identifier: 0BSD
#include "HYDRONOVA_R20.hpp"
namespace milletstoned::lot32 {
using U=lot28::U;using Ratio=lot28::Ratio;
inline constexpr unsigned SUBSTRATE_MM=150,SECTORS=5;
struct Substrate { static constexpr unsigned extent_mm=SUBSTRATE_MM; };
struct RoundedRadiansPerSquareSigma {Ratio value{};};
inline constexpr bool SIGMA_QUALIFIED=false;
// Symbolic pitch only. No conversion to SI angular momentum or station spacing.
constexpr bool pitch(Ratio raw,RoundedRadiansPerSquareSigma& out){
 Ratio z{};if(!raw.n||!lot26::reduce(raw,z))return false;out={z};return true;
}
// Round nonnegative rational to integer quanta, ties to odd; no doubled remainder overflow.
constexpr bool round_odd(Ratio x,U& out){
 if(!x.d)return false;
 U q=x.n/x.d,r=x.n%x.d;
 if(r>x.d-r||(r==x.d-r&&!(q&1ULL))){if(q==~0ULL)return false;++q;}
 out=q;return true;
}
enum class Signal {zero,one,awaited,invalid};
constexpr Signal resolve(unsigned p){
 return p==1?Signal::one:p==5?Signal::zero:p>=2&&p<=4?Signal::awaited:Signal::invalid;
}
constexpr Signal exclusive(Signal a,Signal b){
 if((a!=Signal::zero&&a!=Signal::one&&a!=Signal::awaited)||(b!=Signal::zero&&b!=Signal::one&&b!=Signal::awaited))return Signal::invalid;
 if(a==Signal::awaited||b==Signal::awaited)return Signal::awaited;
 if((a!=Signal::one&&a!=Signal::zero)||(b!=Signal::one&&b!=Signal::zero))return Signal::invalid;
 return a==b?Signal::zero:Signal::one;
}
struct Ledger {U count[5]{};U total{};unsigned next=1;};
constexpr bool witness(const Ledger& s){
 if(s.next<1||s.next>5||s.next!=s.total%5+1)return false;
 U left=s.total;
 for(unsigned i=0;i<5;++i){
 const U expected=s.total/5+(i<s.total%5?1ULL:0ULL);
 if(s.count[i]!=expected||s.count[i]>left)return false;
 left-=s.count[i];
 }return left==0;
}
constexpr bool tick(Ledger& s,unsigned period){
 if(!witness(s)||period!=s.next||s.total==~0ULL)return false;
 Ledger z=s;++z.count[period-1];++z.total;z.next=period==5?1:period+1;
 if(!witness(z))return false;s=z;return true;
}
constexpr bool utilization_accounting(const Ledger& s,Ratio& out){
 if(!witness(s)||!s.total)return false;
 U sum=0;for(auto n:s.count)sum+=n;
 return lot26::reduce({sum,s.total},out);
}
// 100% logical time accounting, not physical utilization.
inline constexpr unsigned BONDS[5]={1,4,7,6,2};
enum class BondStatus {valid,apt_tornapartu};
constexpr BondStatus bonds(const unsigned (&b)[5]){
 unsigned total=0;
 for(unsigned i=0;i<5;++i){if(b[i]!=BONDS[i])return BondStatus::apt_tornapartu;total+=b[i];}
 return total==20?BondStatus::valid:BondStatus::apt_tornapartu;
}
static_assert(bonds(BONDS)==BondStatus::valid);
struct Frame {Substrate substrate{};RoundedRadiansPerSquareSigma angular_pitch{};Ledger time{};lot31::Model hydro{};unsigned bond[5]{};unsigned modulation{},symbol{};Ratio phase{};};
constexpr bool reconcile(const Frame& f){
 RoundedRadiansPerSquareSigma p{};unsigned decoded=0;Ratio expected{};
 return pitch(f.angular_pitch.value,p)&&p.value.n==f.angular_pitch.value.n&&p.value.d==f.angular_pitch.value.d&&
 witness(f.time)&&lot31::valid(f.hydro)&&bonds(f.bond)==BondStatus::valid&&
 lot30::encode(f.modulation,f.symbol,expected)&&lot30::decode(f.modulation,f.phase,decoded)&&decoded==f.symbol&&
 lot26::equal(expected,f.phase);
}
inline constexpr bool RELEASE_HOLD=true;
}
