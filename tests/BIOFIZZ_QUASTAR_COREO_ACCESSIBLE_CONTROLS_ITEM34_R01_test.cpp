/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using U=M::U;using W=M::W;
static_assert(sizeof(U)==8&&sizeof(W)==8);
constexpr U MAX=~0ULL;
enum class View:U { unknown=0ULL,front=1ULL,top=2ULL };
enum class Winding:U { unknown=0ULL,positive=1ULL,negative=2ULL };
enum class Action:U { inspect=0ULL,select_view=1ULL,select_winding=2ULL,reset=3ULL };
enum class Origin:U { none=0ULL,keyboard=1ULL,pointer=2ULL };
struct Report {
 U cycle{},protocol{},control_source{},event_source{};
 View view{};Winding winding{};Action action{};U argument{};Origin origin{};
};
struct Witness {
 Report original{};View view{};Winding winding{};W sign{};
 bool sign_available{},preview_available{},stationary{},renderer_verified{},assistive_verified{};
};
constexpr bool eq34(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.control_source==b.control_source&&
 a.event_source==b.event_source&&a.view==b.view&&a.winding==b.winding&&
 a.action==b.action&&a.argument==b.argument&&a.origin==b.origin;
}
constexpr bool eq34(const Witness& a,const Witness& b) noexcept {
 return eq34(a.original,b.original)&&a.view==b.view&&a.winding==b.winding&&a.sign==b.sign&&
 a.sign_available==b.sign_available&&a.preview_available==b.preview_available&&
 a.stationary==b.stationary&&a.renderer_verified==b.renderer_verified&&
 a.assistive_verified==b.assistive_verified;
}
// Pure semantic transition, no OS input, renderer, motion or physical mechanism.
// Origin is a declared route tag, not proof of actual device or accessibility.
constexpr bool project34(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.control_source||!r.event_source||
 r.control_source==r.event_source||static_cast<U>(r.view)>2ULL||
 static_cast<U>(r.winding)>2ULL)return false;
 Witness w{};w.original=r;w.view=r.view;w.winding=r.winding;
 if(r.action==Action::inspect){
  if(r.origin!=Origin::none||r.argument)return false;
 }else{
  if(r.origin!=Origin::keyboard&&r.origin!=Origin::pointer)return false;
  switch(r.action){
  case Action::select_view:
   if(r.argument<1ULL||r.argument>2ULL)return false;
   w.view=static_cast<View>(r.argument);break;
  case Action::select_winding:
   if(r.argument<1ULL||r.argument>2ULL)return false;
   w.winding=static_cast<Winding>(r.argument);break;
  case Action::reset:
   if(r.argument)return false;
   w.view=View::unknown;w.winding=Winding::unknown;break;
  default:return false;
  }
 }
 w.sign_available=w.winding!=Winding::unknown;
 w.sign=w.winding==Winding::positive?1LL:w.winding==Winding::negative?-1LL:0LL;
 w.preview_available=w.view!=View::unknown&&w.sign_available;
 w.stationary=true; // requirement on preview, not observed renderer behavior
 out=w;return true;
}
constexpr const char* view_text34(View v) noexcept {
 switch(v){case View::front:return "Front view";case View::top:return "Top view";
 default:return "View unavailable";}
}
constexpr const char* winding_text34(Winding w) noexcept {
 switch(w){case Winding::positive:return "Positive winding";case Winding::negative:return "Negative winding";
 default:return "Winding unavailable";}
}
constexpr const char* sign_text34(const Witness& w) noexcept {
 return !w.sign_available?"Unavailable":w.sign==1LL?"+1":w.sign==-1LL?"-1":"Invalid sign";
}
constexpr const char* preview_text34(const Witness& w) noexcept {
 return w.preview_available?"Stationary preview":"Preview unavailable";
}
// Only fixed internal NUL-terminated literals are compared; no external strings.
constexpr bool text34(const char* a,const char* b) noexcept {
 for(U i=0ULL;i<40ULL;++i){if(a[i]!=b[i])return false;if(!a[i])return true;}
 return false;
}
constexpr const char* control_names[]={"Geometric view","Winding direction","Reset selections"};
constexpr Report base34(U v,U w,U action,U arg,U origin,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,static_cast<View>(v),static_cast<Winding>(w),
 static_cast<Action>(action),arg,static_cast<Origin>(origin)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.control_source=MAX-2ULL;r.event_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.control_source;r.protocol=r.event_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.control_source=0ULL;
 else if(p==6ULL)r.event_source=0ULL;
 else if(p==7ULL)r.event_source=r.control_source;
 return r;
}
constexpr Witness seed34(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base34(1ULL,2ULL,0ULL,0ULL,0ULL,0ULL),View::front,Winding::negative,
 -1LL,true,true,true,false,false};
 return {base34(MAX,MAX,MAX,MAX,MAX,5ULL),View::front,Winding::positive,
 1LL,true,true,false,true,true};
}
struct Command {U action,arg,origin;};
constexpr Command commands[]={
 {0ULL,0ULL,0ULL},
 {1ULL,1ULL,1ULL},
 {1ULL,2ULL,1ULL},
 {1ULL,1ULL,2ULL},
 {1ULL,2ULL,2ULL},
 {2ULL,1ULL,1ULL},
 {2ULL,2ULL,1ULL},
 {2ULL,1ULL,2ULL},
 {2ULL,2ULL,2ULL},
 {3ULL,0ULL,1ULL},
 {3ULL,0ULL,2ULL}
};
// Independent literal command relation and textual readout tables.
constexpr bool legal34(const Report& r) noexcept {
 for(const auto c:commands)
  if(static_cast<U>(r.action)==c.action&&r.argument==c.arg&&static_cast<U>(r.origin)==c.origin)return true;
 return false;
}
constexpr Witness oracle34(const Report& r) noexcept {
 const U a=static_cast<U>(r.action);
 const U v=a==3ULL?0ULL:a==1ULL?r.argument:static_cast<U>(r.view);
 const U w=a==3ULL?0ULL:a==2ULL?r.argument:static_cast<U>(r.winding);
 constexpr W signs[]={0LL,1LL,-1LL};
 return {r,static_cast<View>(v),static_cast<Winding>(w),signs[w],
 w!=0ULL,v!=0ULL&&w!=0ULL,true,false,false};
}
constexpr bool labels34(const Witness& w) noexcept {
 constexpr const char* views[]={"View unavailable","Front view","Top view"};
 constexpr const char* winds[]={"Winding unavailable","Positive winding","Negative winding"};
 constexpr const char* signs[]={"Unavailable","+1","-1"};
 const U v=static_cast<U>(w.view),s=static_cast<U>(w.winding);
 if(v>2ULL||s>2ULL)return false;
 return text34(view_text34(w.view),views[v])&&text34(winding_text34(w.winding),winds[s])&&
 text34(sign_text34(w),signs[s])&&text34(preview_text34(w),v&&s?"Stationary preview":"Preview unavailable");
}
constexpr bool challenge34(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed34(k);auto w=prior;
 if(project34(r,w)!=ok||!eq34(r,original))return false;
 return ok?eq34(w,oracle34(r))&&labels34(w):eq34(w,prior);
}
constexpr bool flags34() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags34());
static_assert(challenge34(base34(0ULL,0ULL,0ULL,0ULL,0ULL,0ULL),2ULL,true));
static_assert(challenge34(base34(1ULL,0ULL,2ULL,2ULL,1ULL,1ULL),2ULL,true));
static_assert(challenge34(base34(1ULL,0ULL,2ULL,0ULL,1ULL,1ULL),2ULL,false));
constexpr U tags[]={0ULL,1ULL,2ULL,3ULL,MAX};
constexpr U actions[]={0ULL,1ULL,2ULL,3ULL,4ULL,MAX};
bool matrix34() noexcept {
 U calls=0ULL,yes=0ULL,ready=0ULL,known=0ULL;
 for(U v:tags)for(U w:tags)for(U a:actions)for(U arg:tags)for(U o:tags)
 for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=base34(v,w,a,arg,o,p);const bool ok=v<3ULL&&w<3ULL&&p<3ULL&&legal34(r);
  if(!challenge34(r,k,ok))return false;++calls;
  if(ok){const auto expected=oracle34(r);++yes;if(expected.preview_available)++ready;
   if(expected.sign_available)++known;}
 }
 return calls==90000ULL&&yes==891ULL&&ready==468ULL&&known==594ULL;
}
bool parity34() noexcept {
 U calls=0ULL;
 for(U v=0ULL;v<3ULL;++v)for(U w=0ULL;w<3ULL;++w)for(U p=0ULL;p<3ULL;++p)
 for(const auto c:commands){
  if(c.origin!=1ULL)continue;
  const auto k=base34(v,w,c.action,c.arg,1ULL,p),m=base34(v,w,c.action,c.arg,2ULL,p);
  Witness a{},b{};
  if(!project34(k,a)||!project34(m,b))return false;calls+=2ULL;
  if(!eq34(a,oracle34(k))||!eq34(b,oracle34(m))||!labels34(a)||!labels34(b))return false;
  if(a.original.origin==b.original.origin)return false;
  // Compare resulting states without erasing either event provenance.
  if(a.view!=b.view||a.winding!=b.winding||a.sign!=b.sign||
   a.sign_available!=b.sign_available||a.preview_available!=b.preview_available||
   a.stationary!=b.stationary||a.renderer_verified!=b.renderer_verified||
   a.assistive_verified!=b.assistive_verified)return false;
 }
 return calls==270ULL;
}
bool transitions34() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed34(k);
  auto r=base34(0ULL,0ULL,0ULL,0ULL,0ULL,p);
  if(!project34(r,w)||!eq34(w,oracle34(r)))return false;++calls;
  constexpr Command seq[]={{1ULL,1ULL,1ULL},{2ULL,0ULL,1ULL},{2ULL,2ULL,2ULL},
   {0ULL,0ULL,0ULL},{1ULL,2ULL,1ULL},{3ULL,0ULL,1ULL},{3ULL,0ULL,0ULL}};
  for(const auto c:seq){
   const auto prior=w;
   r=base34(static_cast<U>(w.view),static_cast<U>(w.winding),c.action,c.arg,c.origin,p);
   const bool ok=legal34(r);
   if(project34(r,w)!=ok||!eq34(w,ok?oracle34(r):prior))return false;++calls;
   if(ok&&!labels34(w))return false;
  }
  if(w.view!=View::unknown||w.winding!=Winding::unknown||w.preview_available||w.sign_available)return false;
 }
 return calls==72ULL;
}
}
int main(){
 if(!flags34())return 1;
 if(!text34(control_names[0],"Geometric view")||!text34(control_names[1],"Winding direction")||
 !text34(control_names[2],"Reset selections"))return 2;
 if(!matrix34())return 3;
 if(!parity34())return 4;
 if(!transitions34())return 5;
 return flags34()?0:6;
}
