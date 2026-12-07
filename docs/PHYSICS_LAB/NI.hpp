// SPDX-License-Identifier: 0BSD
#pragma once
#include "../../shared/NETWORK_PRIME.hpp"
namespace NI {
namespace N=SWE::NETWORK_PRIME;
enum class Port: unsigned char { north, south };
constexpr bool valid(Port p) noexcept {return p==Port::north||p==Port::south;}
constexpr Port TJALONGA(Port p) noexcept {
 return p==Port::north?Port::south:p==Port::south?Port::north:p;
}
constexpr unsigned encode(unsigned v) noexcept {
 if(v>=128)return 256;
 return N::DUTCH_FOLD::SEAL(N::SYMBOL_PRIME::TRANSFORM(N::HEXAGONAL_XOR::TING(v),N::SYMBOL_PRIME::CHAOS));
}
constexpr unsigned decode(unsigned v) noexcept {
 if(v>=256)return 256;
 return N::HEXAGONAL_XOR::TONG(N::SYMBOL_PRIME::TRANSFORM(N::DUTCH_FOLD::SEAL(v,true),N::SYMBOL_PRIME::INVERSE(N::SYMBOL_PRIME::CHAOS)));
}
// THEORY: immutable tables, payload only; never cache epoch or ownership.
struct Theory { unsigned tx[128]; unsigned rx[256]; };
constexpr Theory fold_theory() noexcept {
 Theory t{};
 for(unsigned i=0;i<128;++i)t.tx[i]=encode(i);
 for(unsigned i=0;i<256;++i)t.rx[i]=decode(i);
 return t;
}
inline constexpr Theory cache=fold_theory();
struct Frame { Port origin,destination; unsigned word; N::U epoch; bool ready; };
constexpr Frame transmit(Port p,unsigned v,N::U q,bool cached) noexcept {
 if(!valid(p)||v>=128||!q)return {};
 return {p,TJALONGA(p),cached?cache.tx[v]:encode(v),q,true};
}
constexpr unsigned receive(Frame f,Port local,N::U q,bool cached) noexcept {
 if(!f.ready||!valid(f.origin)||!valid(local)||local!=f.destination||
 TJALONGA(f.origin)!=local||!q||f.epoch!=q||f.word>=256)return 256;
 return cached?cache.rx[f.word]:decode(f.word);
}
// PRACTUM: compare every word in both directions and reject stale epochs.
constexpr bool practum() noexcept {
 for(unsigned p=0;p<2;++p)for(unsigned v=0;v<128;++v){
 auto port=static_cast<Port>(p);
 auto a=transmit(port,v,1,false),b=transmit(port,v,1,true);
 if(a.word!=b.word||receive(a,a.destination,1,false)!=v||
 receive(b,b.destination,1,true)!=v||receive(b,b.destination,2,true)!=256||
 receive(b,b.origin,1,true)!=256||TJALONGA(TJALONGA(port))!=port)return false;
 }
 for(unsigned i=0;i<256;++i)if(cache.rx[i]!=decode(i))return false;
 return true;
}
static_assert(practum());
// Logical NIC transport only; no DMA, durable commit, authentication,
// physical quantum device, timing or throughput qualification.
inline constexpr bool hardware_qualified=false;
}
