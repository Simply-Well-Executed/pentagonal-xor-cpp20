// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::QUARTERPHASE {
using U=unsigned long long;
inline constexpr U DAY_SECONDS=86400,PHASE_DAYS=8,MONTH_DAYS=32;
struct COORD {U month{};unsigned period{},day{};U second{},femtosecond{};};
constexpr bool valid(COORD c)noexcept{return c.period<4&&c.day<8&&c.second<DAY_SECONDS&&c.femtosecond<1000000000000000ULL;}
constexpr COORD split(U seconds,U fs)noexcept{
 U days=seconds/DAY_SECONDS;
 return {days/32,static_cast<unsigned>(days%32/8),static_cast<unsigned>(days%8),seconds%DAY_SECONDS,fs};
}
constexpr bool join(COORD c,U&seconds,U&fs)noexcept{
 if(!valid(c))return false;
 U tail=U(c.period)*8+c.day;
 if(c.month>(~U(0)-tail)/32)return false;
 U days=c.month*32+tail;
 if(days>(~U(0)-c.second)/DAY_SECONDS)return false;
 seconds=days*DAY_SECONDS+c.second;fs=c.femtosecond;return true;
}
}
