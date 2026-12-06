// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::XQ {
using U=unsigned long long;
enum class STAGE : unsigned char { IQ,OQ,PQ };
enum class DIRECTION : unsigned char { YANG,YIN };
enum class CENTRIX : unsigned char { XQ,YQ };
enum class STATE : unsigned char { UNKNOWN,PASS,FAIL };
enum class STATUS : unsigned char { HOLD,CONFLICT,GOOD };
struct ROUTE { STAGE stage[3]; DIRECTION direction; CENTRIX center; };
inline constexpr ROUTE YANG{{STAGE::IQ,STAGE::OQ,STAGE::PQ},DIRECTION::YANG,CENTRIX::XQ};
inline constexpr ROUTE YIN{{STAGE::PQ,STAGE::OQ,STAGE::IQ},DIRECTION::YIN,CENTRIX::YQ};
constexpr ROUTE INVERSE(ROUTE r) noexcept {
 return {{r.stage[2],r.stage[1],r.stage[0]},r.direction==DIRECTION::YANG?DIRECTION::YIN:DIRECTION::YANG,r.center==CENTRIX::XQ?CENTRIX::YQ:CENTRIX::XQ};
}
struct RECORD { STAGE stage; U revision,protocol,evidence; STATE state; };
struct INPUT { RECORD canonical[3]; U revision,protocol,author,reviewer; bool review_confirmed; };
struct RECEIPT { INPUT original; ROUTE route; RECORD ordered[3]; bool gate[5]; bool parity; STATUS status; bool release_authorized; };
constexpr RECEIPT REVIEW(INPUT in,DIRECTION d) noexcept {
 RECEIPT r{in,d==DIRECTION::YANG?YANG:YIN,{},{},false,STATUS::HOLD,false};
 if(d!=DIRECTION::YANG&&d!=DIRECTION::YIN)return r;
 bool conflict=false,distinct=true;
 for(unsigned i=0;i<3;++i){
  const auto x=in.canonical[i];
  r.ordered[i]=in.canonical[static_cast<unsigned>(r.route.stage[i])];
  const bool bound=in.revision&&in.protocol&&x.stage==static_cast<STAGE>(i)&&x.revision==in.revision&&x.protocol==in.protocol&&x.evidence;
  r.gate[i]=bound&&x.state==STATE::PASS;
  if(bound&&x.state==STATE::FAIL)conflict=true;
  for(unsigned j=0;j<i;++j)if(x.evidence==in.canonical[j].evidence)distinct=false;
 }
 r.gate[3]=distinct;
 r.gate[4]=in.author&&in.reviewer&&in.author!=in.reviewer&&in.review_confirmed;
 bool all=true;for(bool b:r.gate){r.parity^=b;all=all&&b;}
 r.status=conflict?STATUS::CONFLICT:all?STATUS::GOOD:STATUS::HOLD;
 return r;
}
constexpr bool FIXTURE() noexcept {
 INPUT in{{{STAGE::IQ,1,1,1,STATE::PASS},{STAGE::OQ,1,1,2,STATE::PASS},{STAGE::PQ,1,1,3,STATE::PASS}},1,1,1,2,true};
 auto x=REVIEW(in,DIRECTION::YANG),y=REVIEW(in,DIRECTION::YIN);
 if(x.status!=STATUS::GOOD||y.status!=STATUS::GOOD||!x.parity||!y.parity||x.release_authorized||y.release_authorized)return false;
 if(x.ordered[0].stage!=STAGE::IQ||y.ordered[0].stage!=STAGE::PQ)return false;
 in.canonical[0].state=STATE::UNKNOWN;in.canonical[2].state=STATE::FAIL;
 if(REVIEW(in,DIRECTION::YIN).status!=STATUS::CONFLICT)return false;
 in.canonical[2].state=STATE::PASS;
 if(REVIEW(in,DIRECTION::YANG).status!=STATUS::HOLD)return false;
 in.canonical[0].state=STATE::PASS;in.reviewer=in.author;
 return REVIEW(in,DIRECTION::YIN).status==STATUS::HOLD;
}
static_assert(INVERSE(INVERSE(YANG)).stage[0]==STAGE::IQ);
static_assert(INVERSE(YANG).center==CENTRIX::YQ);
static_assert(FIXTURE());
inline constexpr bool REVERSE_EXECUTION_AUTHORIZED=false;
inline constexpr bool REGULATORY_QUALIFICATION=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
