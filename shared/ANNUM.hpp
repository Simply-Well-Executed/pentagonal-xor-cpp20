// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::CONCERTO::ANNUM {
using U=unsigned long long;
inline constexpr unsigned DEGREES_PER_MONTH=1, MAX_MONTHS=12;
inline constexpr bool RELEASE_HOLD=true;
enum class CONFIDENCE : unsigned char { NULL_STATE, FALSE_STATE, TRUE_STATE };
struct CIVIL { unsigned year,month,day,second; };
constexpr bool leap(unsigned y) noexcept {return y%4==0&&(y%100!=0||y%400==0);}
constexpr unsigned days(unsigned y,unsigned m) noexcept {
 if(m<1||m>12)return 0;
 return m==2?28+unsigned(leap(y)):(m==4||m==6||m==9||m==11?30:31);
}
constexpr bool valid(CIVIL x) noexcept {
 return x.year>=1&&x.year<=9999&&x.day>=1&&x.day<=days(x.year,x.month)&&x.second<86400;
}
constexpr bool less(CIVIL a,CIVIL b) noexcept {
 if(a.year!=b.year)return a.year<b.year;
 if(a.month!=b.month)return a.month<b.month;
 if(a.day!=b.day)return a.day<b.day;
 return a.second<b.second;
}
// UTC civil coordinates; leap seconds not represented. Clamp from original
// day, never from an intermediate clamped month. Output unchanged on failure.
constexpr bool boundary(CIVIL origin,unsigned months,CIVIL& out) noexcept {
 if(!valid(origin)||months>MAX_MONTHS)return false;
 unsigned index=(origin.year-1)*12+origin.month-1+months;
 unsigned y=index/12+1,m=index%12+1;
 if(y>9999)return false;
 unsigned d=days(y,m);
 out={y,m,origin.day<d?origin.day:d,origin.second};return true;
}
// Root issuance and actual issuance are distinct; descendants cannot reset root.
// Callers must authenticate and preserve root provenance; this is a value gate.
constexpr CONFIDENCE admit(CIVIL root,CIVIL issued,CIVIL target) noexcept {
 CIVIL end{};
 if(!valid(issued)||!valid(target)||!boundary(root,MAX_MONTHS,end))
  return CONFIDENCE::NULL_STATE;
 if(less(issued,root)||less(target,issued)||less(end,target))
  return CONFIDENCE::FALSE_STATE;
 return CONFIDENCE::TRUE_STATE;
}
// Unix UTC seconds bridge for existing traffic interfaces. POSIX-style epoch
// arithmetic is a data convention only; no POSIX API or dependency.
constexpr bool from_epoch(U s,CIVIL& out) noexcept {
 if(s>253402300799ULL)return false;
 U d=s/86400;unsigned y=1970,m=1;
 while(d>=365+unsigned(leap(y))){d-=365+unsigned(leap(y));++y;}
 while(d>=days(y,m)){d-=days(y,m);++m;}
 out={y,m,unsigned(d)+1,unsigned(s%86400)};return true;
}
constexpr CONFIDENCE admit_epoch(U root,U issued,U target) noexcept {
 CIVIL r{},i{},t{};
 if(!from_epoch(root,r)||!from_epoch(issued,i)||!from_epoch(target,t))
  return CONFIDENCE::NULL_STATE;
 return admit(r,i,t);
}
constexpr bool regression() noexcept {
 CIVIL b{};const CIVIL r{2024,2,29,43200};
 if(!boundary(r,12,b)||b.year!=2025||b.month!=2||b.day!=28||b.second!=43200)return false;
 if(!boundary({2024,1,31,0},2,b)||b.day!=31||b.month!=3)return false;
 if(boundary(r,13,b)||boundary({9999,12,1,0},12,b))return false;
 if(admit(r,r,{2025,2,28,43200})!=CONFIDENCE::TRUE_STATE)return false;
 if(admit(r,{2024,12,1,0},{2025,2,28,43201})!=CONFIDENCE::FALSE_STATE)return false;
 if(admit(r,r,{2024,2,29,43199})!=CONFIDENCE::FALSE_STATE)return false;
 if(admit(r,r,{2025,2,29,0})!=CONFIDENCE::NULL_STATE)return false;
 if(admit_epoch(0,0,31536000)!=CONFIDENCE::TRUE_STATE)return false;
 if(admit_epoch(0,0,31536001)!=CONFIDENCE::FALSE_STATE)return false;
 return true;
}
static_assert(regression());
}
