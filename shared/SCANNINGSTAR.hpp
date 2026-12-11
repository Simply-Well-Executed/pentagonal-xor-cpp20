// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::SCANNINGSTAR {
enum class STATE:unsigned char{HOLD,PASS,FAIL};
class BOOLEANSTAR final{
 bool observed_[5]{true,true,true,true,true};unsigned witnessed_=0;bool contradiction_=false;
public:
 constexpr bool scan(unsigned lane,bool evidence)noexcept{
 if(lane>=5)return false;unsigned b=1u<<lane;
 if(witnessed_&b){if(observed_[lane]!=evidence)contradiction_=true;return false;}
 observed_[lane]=evidence;witnessed_|=b;return true;}
 constexpr STATE loopback0()const noexcept{
 if(contradiction_)return STATE::FAIL;
 for(unsigned i=0;i<5;++i)if((witnessed_&(1u<<i))&&!observed_[i])return STATE::FAIL;
 return witnessed_==31u?STATE::PASS:STATE::HOLD;}
};
}
