// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMINSTAR.hpp"
namespace GLONASS::SUMINSTAR::REGULAR {
using U=::GLONASS::SUMINSTAR::U;
// Original implementation. Kleene RM-704 (1951), sections 7.1 and 9.
// Finite alphabet 0..15; epsilon is internal, never an input event.
// Each expression has a nonempty duration when it accepts.
enum class OP { ATOM, UNION, PRODUCT, REPEAT };
struct TERM {OP op{};unsigned a{},b{};};
struct MACHINE {
 unsigned n{},start{},finish{};
 U eps[64]{},step[64][16]{};
 bool ready=false;
};
constexpr U bit(unsigned i) noexcept{return 1ULL<<i;}
constexpr bool room(const MACHINE& m,unsigned k) noexcept{return m.n<=64-k;}
struct FRAGMENT {unsigned first{},last{};};
 // Postfix tree: references must precede their parent. Expand shared terms
 // independently, with a strict state budget; no partial publication.
constexpr bool build(MACHINE& m,const TERM* t,unsigned i,unsigned depth,FRAGMENT& out) noexcept {
 if(depth>=32||!room(m,2))return false;
 const unsigned s=m.n++,e=m.n++;
 const auto x=t[i];
 if(x.op==OP::ATOM){
  if(!x.a||x.a>65535||x.b)return false;
  for(unsigned c=0;c<16;++c)if(x.a&(1u<<c))m.step[s][c]|=bit(e);
 }else{
  if(x.a>=i||x.b>=i)return false;
  FRAGMENT a{},b{};
  if(!build(m,t,x.a,depth+1,a)||!build(m,t,x.b,depth+1,b))return false;
  // RM704 product EF means F first, then E in forward stream order.
  if(x.op==OP::UNION){m.eps[s]|=bit(a.first)|bit(b.first);m.eps[a.last]|=bit(e);m.eps[b.last]|=bit(e);}
  else if(x.op==OP::PRODUCT){m.eps[s]|=bit(b.first);m.eps[b.last]|=bit(a.first);m.eps[a.last]|=bit(e);}
  // E*F is F followed by zero or more E, not a standalone empty event.
  else if(x.op==OP::REPEAT){m.eps[s]|=bit(b.first);m.eps[b.last]|=bit(e)|bit(a.first);m.eps[a.last]|=bit(e)|bit(a.first);}
  else return false;
 }
 out={s,e};return true;
}
constexpr bool compile(const TERM* t,unsigned count,MACHINE& out) noexcept {
 if(!t||!count||count>32)return false;
 MACHINE m{};FRAGMENT f{};
 if(!build(m,t,count-1,0,f))return false;
 m.start=f.first;m.finish=f.last;m.ready=true;out=m;return true;
}
constexpr U mask(unsigned n) noexcept{return n==64?~0ULL:(bit(n)-1);}
constexpr bool valid(const MACHINE& m) noexcept {
 if(!m.ready||!m.n||m.n>64||m.start>=m.n||m.finish>=m.n)return false;
 const U allowed=mask(m.n);
 for(unsigned i=0;i<m.n;++i){
  if(m.eps[i]&~allowed)return false;
  for(unsigned c=0;c<16;++c)if(m.step[i][c]&~allowed)return false;
 }
 return true;
}
constexpr U closure(const MACHINE& m,U v) noexcept {
 for(unsigned k=0;k<m.n;++k){U next=v;for(unsigned i=0;i<m.n;++i)if(v&bit(i))next|=m.eps[i];if(next==v)break;v=next;}
 return v;
}
enum class RESULT { HOLD, NO_MATCH, MATCH };
 // initial=true anchors at stream initiation; false allows a suffix ending
 // at the final symbol. No implicit restart across distinct records.
constexpr RESULT recognize(const MACHINE& m,const unsigned* data,unsigned count,bool initial=true) noexcept {
 if(!valid(m)||(!data&&count))return RESULT::HOLD;
 for(unsigned i=0;i<count;++i)if(data[i]>=16)return RESULT::HOLD;
 if(!count)return RESULT::NO_MATCH;
 U seed=closure(m,bit(m.start)),v=seed;
 for(unsigned k=0;k<count;++k){
  if(!initial)v|=seed;
  U next=0;for(unsigned i=0;i<m.n;++i)if(v&bit(i))next|=m.step[i][data[k]];
  v=closure(m,next);
 }
 return v&bit(m.finish)?RESULT::MATCH:RESULT::NO_MATCH;
}
// Independently owned immutable-in-interface sorted snapshot.
// Prefix keys use all eleven axes. No mutation of the old INDEXTER.
template<unsigned N> class SEARCH {
 static_assert(N>0&&N<=4096);
 ROW rows[N]{};unsigned order[N]{},inverse[N]{},count{};bool sealed=false;
 static constexpr int compare(const ROW& a,const ROW& b,unsigned d) noexcept {
  for(unsigned i=0;i<d;++i){auto x=axis(a,i),y=axis(b,i);if(x<y)return -1;if(x>y)return 1;}return 0;
 }
public:
 struct RANGE {unsigned first{},last{};bool ready=false;};
 constexpr bool load(const ROW* r,unsigned n) noexcept {
  if(sealed||!r||!n||n>N)return false;
  for(unsigned i=0;i<n;++i){
   if(!::GLONASS::SUMINSTAR::valid(r[i]))return false;
   for(unsigned j=0;j<i;++j)if(r[i].core.address==r[j].core.address)return false;
  }
  for(unsigned i=0;i<n;++i){rows[i]=r[i];unsigned j=i;while(j&&compare(rows[i],rows[order[j-1]],11)<0){order[j]=order[j-1];--j;}order[j]=i;}
  for(unsigned i=0;i<n;++i)inverse[order[i]]=i;
  count=n;sealed=true;return true;
 }
 constexpr RANGE find(const QUERY& q) const noexcept {
  if(!sealed||!q.dimensions||q.dimensions>11||!::GLONASS::SUMINSTAR::valid(q.key))return {};
  unsigned lo=0,hi=count;while(lo<hi){unsigned m=lo+(hi-lo)/2;if(compare(rows[order[m]],q.key,q.dimensions)<0)lo=m+1;else hi=m;}
  const unsigned first=lo;hi=count;while(lo<hi){unsigned m=lo+(hi-lo)/2;if(compare(rows[order[m]],q.key,q.dimensions)<=0)lo=m+1;else hi=m;}
  return {first,lo,true};
 }
 constexpr bool qaeser1(unsigned p,unsigned& slot) const noexcept {if(!sealed||p>=count)return false;slot=order[p];return true;}
 constexpr bool qaeser2(unsigned slot,unsigned& p) const noexcept {if(!sealed||slot>=count)return false;p=inverse[slot];return true;}
 constexpr bool get(unsigned p,ROW& out) const noexcept {unsigned slot=0;if(!qaeser1(p,slot))return false;out=rows[slot];return true;}
 // Caller supplies explicit event stream for this record; no implicit
 // conversion of historical dates or missing fields into event symbols.
 constexpr RESULT event_at(unsigned p,const MACHINE& m,const unsigned* data,unsigned n,bool initial=true) const noexcept {
  if(!sealed||p>=count)return RESULT::HOLD;
  return recognize(m,data,n,initial);
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
