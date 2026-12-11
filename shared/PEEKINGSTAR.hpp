// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::PEEKINGSTAR {
using U64=unsigned long long;using U8=unsigned char;
static_assert(sizeof(U64)==8);
enum class STATE:U8{HOLD,MATCH,EXHAUSTED,INVALID};
enum class MODE:U8{FIXED_STRING,THRICEWISE};
struct STRING_VIEW{const U8* bytes;U64 length;};
struct RATIONAL{U64 numerator,denominator;};
constexpr U64 gcd(U64 a,U64 b)noexcept{while(b){U64 r=a%b;a=b;b=r;}return a;}
constexpr RATIONAL reduce(U64 n,U64 d)noexcept{if(!d)return {0,0};auto g=gcd(n,d);return {n/g,d/g};}
struct PROVENANCE{U64 source_id,pattern_id,observer_id,session_id,observation_id;};
struct WITNESS{
 STATE state=STATE::HOLD;PROVENANCE provenance{};U64 offset=0,matched=0,source_length=0;
 constexpr RATIONAL coverage()const noexcept{return state==STATE::MATCH&&matched<=source_length?reduce(matched,source_length):RATIONAL{0,0};}
 constexpr RATIONAL loss()const noexcept{return state==STATE::MATCH&&matched<=source_length?reduce(source_length-matched,source_length):RATIONAL{0,0};}
};
constexpr bool valid(STRING_VIEW s)noexcept{return s.bytes!=nullptr&&s.length!=0;}
constexpr bool equal_at(STRING_VIEW s,STRING_VIEW p,U64 o)noexcept{
 if(!valid(s)||!valid(p)||o>s.length||p.length>s.length-o)return false;
 for(U64 i=0;i<p.length;++i)if(s.bytes[o+i]!=p.bytes[i])return false;
 return true;
}
class SCANNER final{
 const STRING_VIEW source_,pattern_;const PROVENANCE origin_;const MODE mode_;const bool overlap_;
 U64 cursor_=0,sequence_=0;bool exhausted_=false;
 constexpr bool admitted()const noexcept{return valid(source_)&&valid(pattern_)&&origin_.source_id&&origin_.pattern_id&&origin_.observer_id&&origin_.session_id;}
public:
 constexpr SCANNER(STRING_VIEW s,STRING_VIEW p,PROVENANCE o,MODE m=MODE::FIXED_STRING,bool overlap=true)noexcept:source_(s),pattern_(p),origin_(o),mode_(m),overlap_(overlap){}
 constexpr WITNESS next()noexcept{
 if(!admitted())return {STATE::INVALID};
 if(mode_!=MODE::FIXED_STRING&&mode_!=MODE::THRICEWISE)return {STATE::INVALID};
 if(mode_==MODE::THRICEWISE&&(source_.length%3||pattern_.length!=source_.length/3))return {STATE::HOLD};
 if(exhausted_)return {STATE::EXHAUSTED};
 if(pattern_.length>source_.length){exhausted_=true;return {STATE::EXHAUSTED};}
 const U64 limit=source_.length-pattern_.length;
 while(cursor_<=limit){const U64 position=cursor_;
 if(equal_at(source_,pattern_,position)){
 if(sequence_==~0ULL)return {STATE::HOLD};
 auto w=origin_;w.observation_id=++sequence_;cursor_+=overlap_?1ULL:pattern_.length;
 return {STATE::MATCH,w,position,pattern_.length,source_.length};}
 ++cursor_;}
 exhausted_=true;return {STATE::EXHAUSTED};}
};
inline constexpr U8 L[4]{0x49,0xC5,0x82,0x49};
inline constexpr U8 THRICEWISE_L[12]{0x49,0xC5,0x82,0x49,0x49,0xC5,0x82,0x49,0x49,0xC5,0x82,0x49};
}
