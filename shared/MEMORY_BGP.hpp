// SPDX-License-Identifier: 0BSD
#pragma once
#include "MEMORY_NAT.hpp"
namespace MEMORY_BGP {
using U64=MEMORY_NAT::U64;
// Offline path-vector-inspired reachability only. No BGP messages or sockets.
enum class STATUS : unsigned char {HOLD,LOOP,INVALID,VALID};
template<unsigned N> requires(N>0)
struct PATH {U64 realm[N]{};unsigned count{};};
template<unsigned N>
constexpr STATUS QUALIFY(PATH<N> p,U64 local) noexcept {
    if(!local||!p.count||p.count>N)return STATUS::HOLD;
    for(unsigned i=0;i<p.count;++i){
        if(!p.realm[i])return STATUS::INVALID;
        if(p.realm[i]==local)return STATUS::LOOP;
        for(unsigned j=0;j<i;++j)if(p.realm[i]==p.realm[j])return STATUS::LOOP;
    }
    return STATUS::VALID;
}
}
