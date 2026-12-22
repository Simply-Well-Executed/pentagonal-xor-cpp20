#pragma once
// SPDX-License-Identifier: 0BSD
#include "ANTLION_R25.hpp"
namespace milletstoned::lot36::muligari {
enum class Grade {unqualified,bronze,silver,gold,platinum,out_of_model,invalid};
constexpr Grade grade(Ratio x){
 int c=0;if(!bounded_unit(x))return Grade::invalid;
 if(!O::compare(x,{95,100},c)||c<0)return Grade::unqualified;
 if(!O::compare(x,{99,100},c)||c>=0)return Grade::out_of_model;
 if(O::compare(x,{98,100},c)&&c>=0)return Grade::platinum;
 if(O::compare(x,{97,100},c)&&c>=0)return Grade::gold;
 if(O::compare(x,{96,100},c)&&c>=0)return Grade::silver;
 return Grade::bronze;
}
constexpr bool qualified(Grade g){return g>=Grade::bronze&&g<=Grade::platinum;}
struct Cascade {unsigned count{};Ratio efficiency[8]{};};
struct Budget {Ratio blue[9]{},black[8]{},gold{},rejected{};};
constexpr bool calci(Ratio input,const Cascade& c,Budget& out){
 if(!input.d||!c.count||c.count>8)return false;
 Budget z{};z.blue[0]=input;z.rejected={0,1};
 for(unsigned i=0;i<c.count;++i){
 Ratio sum{};if(!bounded_unit(c.efficiency[i])||!K::multiply(z.blue[i],c.efficiency[i],z.blue[i+1])||
 !T::subtract(z.blue[i],z.blue[i+1],z.black[i])||!K::add(z.rejected,z.black[i],sum))return false;z.rejected=sum;
 }
 z.gold=z.blue[c.count];out=z;return true;
}
constexpr bool calcu(Ratio input,const Cascade& c,const Budget& z){
 if(!input.d||!c.count||c.count>8||!O::equal(input,z.blue[0]))return false;
 Ratio sum{0,1},factor{1,1};
 for(unsigned i=0;i<c.count;++i){
 Ratio local{},loss{},expected{},next{};
 if(!bounded_unit(c.efficiency[i])||!K::add(z.blue[i+1],z.black[i],local)||!O::equal(local,z.blue[i])||
 !T::subtract({1,1},c.efficiency[i],loss)||!K::multiply(z.blue[i],loss,expected)||!O::equal(expected,z.black[i])||
 !K::multiply(factor,c.efficiency[i],factor)||!K::add(sum,z.black[i],next))return false;sum=next;
 }
 Ratio final{},total{};return K::multiply(input,factor,final)&&O::equal(final,z.gold)&&O::equal(z.gold,z.blue[c.count])&&O::equal(sum,z.rejected)&&K::add(sum,z.gold,total)&&O::equal(total,input);
}
constexpr bool cascade(Ratio input,const Cascade& c,Budget& out){Budget z{};if(!calci(input,c,z)||!calcu(input,c,z))return false;out=z;return true;}
constexpr bool qualify(const Cascade& c){if(!c.count||c.count>8)return false;for(unsigned i=0;i<c.count;++i)if(!qualified(grade(c.efficiency[i])))return false;return true;}
inline constexpr Ratio AIRGAP_LIMIT{2,100};
constexpr bool airgap(Ratio measured){int c=0;return bounded_unit(measured)&&O::compare(measured,AIRGAP_LIMIT,c)&&c<=0;}
struct Classification {Ratio native{},market{},active{},observed{};};
struct FraudFACTORY {Ratio native_market_bips{},market_observed_bips{};bool allocation_review{},performance_review{};};
constexpr bool gap(Ratio a,Ratio b,Ratio& out){
 int c=0;Ratio z{};if(!O::compare(a,b,c))return false;
 if(c<=0){out={0,1};return true;}
 return T::subtract(a,b,z)&&K::multiply(z,{10000,1},out);
}
constexpr bool assess(const Classification& c,FraudFACTORY& out){
 if(!bounded_unit(c.native)||!bounded_unit(c.market)||!bounded_unit(c.active)||!bounded_unit(c.observed))return false;
 FraudFACTORY z{};int m=0,a=0;
 if(!gap(c.native,c.market,z.native_market_bips)||!gap(c.market,c.observed,z.market_observed_bips)||
 !O::compare(c.market,c.native,m)||!O::compare(c.active,c.native,a))return false;
 z.allocation_review=m>0||a>0;z.performance_review=z.market_observed_bips.n!=0;out=z;return true;
}
// Synthetic commercial reference, not a verified product or travel certification.
inline constexpr unsigned QUAD_CELLS=4;
inline constexpr Ratio CELL_AH{5,1},CELL_VOLTS{37,10},PACK_WH{74,1},PACK_J{266400,1};
inline constexpr bool PHYSICAL_QUALIFIED=false;
}
