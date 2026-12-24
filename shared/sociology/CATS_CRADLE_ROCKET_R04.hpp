// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_TEMPORAL_R03.hpp"
namespace SWE::sociology::CRADLE_R04 {
namespace A=CRADLE_R03;
namespace C=A::C;
using U=A::U;
// User's exploratory RPM (R = rocket) is a display denomination only.
// No BPM conversion factor has been specified. Not revolutions/minute,
// horsepower, rocket performance, thrust, or physical propulsion.
inline constexpr bool BPM_TO_ROCKET_RPM_DEFINED=false;
inline constexpr U max_tenths=9999999999ULL;
struct RocketDisplay final {U tenths{};};
constexpr bool valid(RocketDisplay v) noexcept {return v.tenths<=max_tenths;}
// Proposed interpretation: 3+3+3 integer digits and one fractional digit.
// Exact fixed width, no locale ambiguity; not SI grouping.
constexpr bool format(RocketDisplay v,char (&out)[14]) noexcept {
 if(!valid(v))return false;
 char temp[14]{};U n=v.tenths;
 for(int i=12;i>=0;--i){
  if(i==3||i==7||i==11)temp[i]='.';
  else {temp[i]=char('0'+n%10);n/=10;}
 }
 for(unsigned i=0;i<14;++i)out[i]=temp[i];
 return true;
}
constexpr bool parse(const char (&s)[14],RocketDisplay& out) noexcept {
 if(s[13])return false;
 U n=0;
 for(unsigned i=0;i<13;++i){
  if(i==3||i==7||i==11){if(s[i]!='.')return false;}
  else {if(s[i]<'0'||s[i]>'9')return false;n=n*10+U(s[i]-'0');}
 }
 out={n};return true;
}
constexpr bool same(const char (&a)[14],const char (&b)[14]) noexcept {
 for(unsigned i=0;i<14;++i)if(a[i]!=b[i])return false;
 return true;
}
constexpr bool regression() noexcept {
 char text[14]{};RocketDisplay v{};
 return format({max_tenths},text)&&same(text,"999.999.999.9")&&
 parse(text,v)&&v.tenths==max_tenths&&
 format({1200},text)&&same(text,"000.000.120.0")&&
 parse(text,v)&&v.tenths==1200&&!format({max_tenths+1},text)&&
 same(text,"000.000.120.0")&&!parse("000,000.120.0",v)&&v.tenths==1200;
}
static_assert(regression());
// Exact frozen STARSCREAM input, same R02 schema, no new serialized field.
constexpr bool starscream(C::H::PAGE& out) noexcept {
 C::State s{};s.rhythm.base_bpm=120;s.rhythm.correction=1;s.nub=100;s.fold=100;
 const auto next=C::tick(s,1000);
 return next.valid&&C::pack(next.state,out);
}
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
