// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::MINTREE {
using U64=unsigned long long;
static_assert(sizeof(U64)==8);
enum class STATE:unsigned char{HOLD,PASS,FAIL};
enum class LANE:unsigned char{LEFT,RIGHT,CENTER};
struct INDEX{bool valid=false;U64 value=0;};
struct EXACT_MIDPOINT{bool valid=false;U64 numerator=0,denominator=2;};
struct FOLD_COORDINATE{bool valid=false;LANE lane=LANE::CENTER;U64 offset=0;};
class FOLD final {
 U64 n_;
public:
 constexpr explicit FOLD(U64 n) noexcept:n_(n){}
 constexpr U64 length()const noexcept{return n_;}
 constexpr U64 pairs()const noexcept{return n_/2;}
 constexpr U64 remainder()const noexcept{return n_%2;}
 constexpr bool has_center()const noexcept{return remainder()==1;}
 constexpr EXACT_MIDPOINT midpoint()const noexcept{return n_?EXACT_MIDPOINT{true,n_-1,2}:EXACT_MIDPOINT{};}
 constexpr INDEX left(U64 i)const noexcept{return i<pairs()?INDEX{true,i}:INDEX{};}
 constexpr INDEX right(U64 i)const noexcept{return i<pairs()?INDEX{true,n_-1-i}:INDEX{};}
 constexpr INDEX center()const noexcept{return has_center()?INDEX{true,pairs()}:INDEX{};}
 constexpr FOLD_COORDINATE encode(U64 i)const noexcept{
 if(i>=n_)return {};
 if(i<pairs())return {true,LANE::LEFT,i};
 if(has_center()&&i==pairs())return {true,LANE::CENTER,0};
 return {true,LANE::RIGHT,n_-1-i};}
 constexpr INDEX decode(FOLD_COORDINATE c)const noexcept{
 if(!c.valid)return {};
 switch(c.lane){case LANE::LEFT:return left(c.offset);case LANE::RIGHT:return right(c.offset);case LANE::CENTER:return c.offset==0?center():INDEX{};}return {};}
 constexpr STATE loopback0(U64 i)const noexcept{auto r=decode(encode(i));return r.valid&&r.value==i?STATE::PASS:STATE::FAIL;}
};
template<class T,U64 N> class STRAND final{
 const T (&source_)[N];const FOLD fold_{N};
public:
 constexpr explicit STRAND(const T (&s)[N])noexcept:source_(s){}
 constexpr const FOLD& geometry()const noexcept{return fold_;}
 constexpr const T* observe(FOLD_COORDINATE c)const noexcept{auto i=fold_.decode(c);return i.valid?&source_[i.value]:nullptr;}
};
}
