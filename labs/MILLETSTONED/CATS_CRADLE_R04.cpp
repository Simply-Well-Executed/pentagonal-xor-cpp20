// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_ROCKET_R04.hpp"
namespace R=SWE::sociology::CRADLE_R04;
namespace H=R::C::H;
int main(){
 if(!R::regression()||R::BPM_TO_ROCKET_RPM_DEFINED)return 1;
 char text[14]{};R::RocketDisplay v{};
 const R::U values[]={0,1,9,10,999,1000,1001,9999999,10000000,9999999999ULL};
 for(const auto n:values)if(!R::format({n},text)||!R::parse(text,v)||v.tenths!=n)return 2;
 H::PAGE a{},b{},out{};H::DIFF d{};
 if(!R::C::pack(R::C::State{},a)||!R::starscream(b))return 3;
 const H::ID i{454,1},j{454,2};
 if(!H::compare(i,j,a,b,d)||d.count!=5||!H::inflate(i,j,a,d,out)||!H::equal(out,b))return 4;
 if(H::inflate({455,1},j,a,d,out)||!H::equal(out,b))return 5;
 if(H::inflate(i,{454,3},a,d,out)||!H::equal(out,b))return 6;
 auto bad=d;bad.changed[0]^=1;
 if(H::inflate(i,j,a,bad,out)||!H::equal(out,b))return 7;
 bad=d;++bad.count;if(H::inflate(i,j,a,bad,out)||!H::equal(out,b))return 8;
 bad=d;bad.parity[0]^=1;if(H::inflate(i,j,a,bad,out)||!H::equal(out,b))return 9;
 // Known limitation: two compensating bit changes in one parity group
 // evade parity. An independently retained target rejects the result.
 bad=d;bad.delta[14]^=1;bad.delta[15]^=1;
 // 14 and 15 straddle groups; use 15 and 16 instead (both changed).
 bad=d;bad.delta[15]^=1;bad.delta[16]^=1;
 if(!H::inflate(i,j,a,bad,out)||H::equal(out,b))return 10;
 return 0;
}
