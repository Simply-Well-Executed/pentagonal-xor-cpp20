// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::PLATINIUM {
enum class STATE:unsigned char{HOLD,PASS,FAIL};
enum class BOND:unsigned{ANCESTRY,DIFFERENTIAL,UNION,REVERSE,CUSTODY,TREE_IDENTITY,FILE_MODE,OBJECT_TYPE,RAW_HASH,LANE_IDENTITY,TEMPORAL,INDEPENDENT_WITNESS,UNCERTAINTY,OBSERVER14};
// Admission contract only: external evidence authentication and durable storage required.
class OBSERVER14 final{
 bool observed_[14]{true,true,true,true,true,true,true,true,true,true,true,true,true,true};
 unsigned witnessed_=0;bool frozen_=false,contradiction_=false;
public:
 static constexpr unsigned FULL_MASK=(1u<<14u)-1u;
 constexpr bool admit(BOND bond,bool evidence)noexcept{
 unsigned i=static_cast<unsigned>(bond);if(frozen_||i>=14)return false;
 unsigned bit=1u<<i;if(witnessed_&bit){if(observed_[i]!=evidence)contradiction_=true;return false;}
 observed_[i]=evidence;witnessed_|=bit;return true;}
 constexpr STATE qualify()const noexcept{
 if(contradiction_)return STATE::FAIL;
 for(unsigned i=0;i<14;++i)if((witnessed_&(1u<<i))&&!observed_[i])return STATE::FAIL;
 return witnessed_==FULL_MASK?STATE::PASS:STATE::HOLD;}
 constexpr bool freeze()noexcept{if(frozen_||qualify()!=STATE::PASS)return false;frozen_=true;return true;}
 constexpr bool frozen()const noexcept{return frozen_;}
};
}
