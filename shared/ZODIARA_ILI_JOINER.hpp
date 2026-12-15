// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA.hpp"
#include "SUMINSTAR_ILI_JOINER.hpp"
namespace GLONASS::ZODIARA::JOINER {
namespace J=::GLONASS::ILI_JOINER;
namespace I=::GLONASS::SUMINSTAR::JOINER;
struct QUERY {J::KEY left{},right{};J::KIND kind{};J::U source{};};
constexpr bool valid(const QUERY& q) noexcept {
 return q.left.catalog&&q.left.person&&q.right.catalog&&q.right.person&&
 !J::equal(q.left,q.right)&&unsigned(q.kind)>=1&&unsigned(q.kind)<=4;
}
constexpr bool matches(const QUERY& q,const J::EVENT& e) noexcept {
 return valid(q)&&q.kind==e.kind&&(!q.source||q.source==e.source)&&J::relates(e,q.left,q.right);
}
template<unsigned N> struct ANSWER {J::EVENT rows[N]{};unsigned count{};bool ready=false;};
template<unsigned N> constexpr bool execute(const I::INDEX<N>& db,const QUERY& q,ANSWER<N>& out) noexcept {
 if(!valid(q)||!db.size())return false;
 ANSWER<N> a{};
 for(unsigned i=0;i<db.size();++i){J::EVENT e{};if(!db.get(i,e))return false;
  if(matches(q,e))a.rows[a.count++]=e;
 }
 a.ready=true;out=a;return true;
}
template<unsigned N> constexpr bool verify(const I::INDEX<N>& db,const QUERY& q,const ANSWER<N>& a) noexcept {
 if(!a.ready||a.count>N||!valid(q)||!db.size())return false;
 unsigned n=0;
 for(unsigned i=0;i<db.size();++i){J::EVENT e{};if(!db.get(i,e))return false;
  if(matches(q,e)){if(n>=a.count||!J::same(e,a.rows[n]))return false;++n;}
 }
 return n==a.count;
}
// Results are evidence records, including conflicts; never a truth proof.
inline constexpr bool RELEASE_HOLD=true;
}
