// SPDX-License-Identifier: 0BSD
#pragma once
#include "BITTPARING_BINDER.hpp"
#include "COMPARTMENT.hpp"
namespace GLONASS::BLOCKCHANGE {
namespace F=::GLONASS::BITTPARING::BINDER;
namespace H=F::H;
using U=::GLONASS::BITTPARING::U;
using STATUS=F::STATUS;
using KEY=::GLONASS::COMPARTMENT::KEY;
namespace T=::GLONASS::COMPARTMENT::T;
enum class STATE { RESIDENT,DIRTY,WRITEBACK_PENDING,PERSISTENCE_VERIFIED,NONRESIDENT };
struct PAGE {
 KEY key{};
 U offset{},extent{},generation{};
 H::Digest seal{};
 STATE state=STATE::RESIDENT;
};
constexpr bool valid(const PAGE& p) noexcept {
 return T::valid(p.key)&&p.generation&&p.extent>=F::HEADER+1&&
 p.extent<=F::MAX_FRAME&&p.offset<=~U(0)-p.extent;
}
template<unsigned N> struct TABLE {
 static_assert(N>0&&N<=4096);
 PAGE entries[N]{};
 unsigned count{};
};
template<unsigned N> constexpr bool insert(TABLE<N>& t,const PAGE& p) noexcept {
 if(t.count>=N||!valid(p)||p.state!=STATE::RESIDENT)return false;
 for(unsigned j=0;j<t.count;++j){
  const auto& q=t.entries[j];
  if(!valid(q)||T::same(q.key,p.key)||
    (p.offset<q.offset+q.extent&&q.offset<p.offset+p.extent))return false;
 }
 t.entries[t.count++]=p;return true;
}
template<unsigned N> constexpr bool locate(const TABLE<N>& t,KEY key,unsigned& out) noexcept {
 if(t.count>N||!T::valid(key))return false;
 for(unsigned j=0;j<t.count;++j)if(T::same(t.entries[j].key,key)){out=j;return true;}
 return false;
}
}
