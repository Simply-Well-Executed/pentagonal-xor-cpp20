// SPDX-License-Identifier: 0BSD
#pragma once
#include "GOVERNOR.hpp"
#include "COMMON_LAW.hpp"
namespace MEMORY_NAT {
using U64=unsigned long long;
inline constexpr unsigned IPV4_CAPACITY=17891328;
struct IPV4 {unsigned char octet[4]{};};
struct IPV6 {unsigned char octet[16]{};};
struct HANDLE {U64 realm{},epoch{},generation{};unsigned slot{};};
enum class STATUS : unsigned char {NULL0,INVALID,FULL,STALE,VALID};
struct RECEIPT {HANDLE handle{};IPV4 v4{};IPV6 v6{};STATUS status=STATUS::NULL0;};
constexpr IPV4 PRIVATE_V4(unsigned i) noexcept {
    if(i<16777216)return {{10,static_cast<unsigned char>((i>>16)&255),static_cast<unsigned char>((i>>8)&255),static_cast<unsigned char>(i&255)}};
    i-=16777216;
    if(i<1048576)return {{172,static_cast<unsigned char>(16+(i>>16)),static_cast<unsigned char>((i>>8)&255),static_cast<unsigned char>(i&255)}};
    i-=1048576;
    if(i<65536)return {{192,168,static_cast<unsigned char>((i>>8)&255),static_cast<unsigned char>(i&255)}};
    return {};
}
// Local display label only: 40-bit caller-assigned realm, 16-bit subnet 0,
// 64-bit slot. Not an RFC4193 global-ID generation algorithm.
constexpr IPV6 PRIVATE_V6(U64 realm,U64 slot) noexcept {
    IPV6 a{};if(!realm||realm>0xffffffffffULL)return a;
    a.octet[0]=0xfd;
    for(unsigned i=0;i<5;++i)a.octet[1+i]=static_cast<unsigned char>((realm>>(8*(4-i)))&255);
    for(unsigned i=0;i<8;++i)a.octet[8+i]=static_cast<unsigned char>((slot>>(8*(7-i)))&255);
    return a;
}
// A borrowed live object registry, not an allocator or OS page table.
// Owner must withdraw before object lifetime ends; external serialization required.
// Unique realm/epoch pair must be assigned by the caller per table lifetime.
template<unsigned N> requires(N>0&&N<=IPV4_CAPACITY)
class TABLE final {
    struct ENTRY {const void* ptr{};U64 generation{};bool active{};};
    ENTRY entries_[N]{};
    const U64 realm_,epoch_;
    unsigned used_{};
    constexpr bool MATCH(HANDLE h) const noexcept {
        return h.realm==realm_&&h.epoch==epoch_&&h.slot<N&&entries_[h.slot].active&&
            !GOVERNOR::JOINER(h.generation,entries_[h.slot].generation);
    }
public:
    constexpr TABLE(U64 realm,U64 epoch) noexcept:realm_(realm),epoch_(epoch){}
    TABLE(const TABLE&)=delete;
    TABLE& operator=(const TABLE&)=delete;
    constexpr RECEIPT REGISTER(const void* ptr) noexcept {
        if(!ptr)return {};
        if(!realm_||realm_>0xffffffffffULL||!epoch_)return {{},{},{},STATUS::INVALID};
        for(unsigned i=0;i<N;++i)if(entries_[i].active&&entries_[i].ptr==ptr)
            return {{realm_,epoch_,entries_[i].generation,i},PRIVATE_V4(i),PRIVATE_V6(realm_,i),STATUS::VALID};
        for(unsigned i=0;i<N;++i){
            auto& e=entries_[i];if(e.active||e.generation==~U64{0})continue;
            ++e.generation;e.ptr=ptr;e.active=true;++used_;
            return {{realm_,epoch_,e.generation,i},PRIVATE_V4(i),PRIVATE_V6(realm_,i),STATUS::VALID};
        }
        return {{},{},{},STATUS::FULL};
    }
    // No address-only resolution: require complete scoped generation handle.
    constexpr const void* RESOLVE(HANDLE h) const noexcept {return MATCH(h)?entries_[h.slot].ptr:nullptr;}
    constexpr STATUS WITHDRAW(HANDLE h) noexcept {
        if(!MATCH(h))return STATUS::STALE;
        auto& e=entries_[h.slot];e.ptr=nullptr;e.active=false;--used_;return STATUS::VALID;
    }
    constexpr unsigned USED() const noexcept{return used_;}
};
static_assert(PRIVATE_V4(0).octet[0]==10);
static_assert(PRIVATE_V4(16777216).octet[0]==172);
static_assert(PRIVATE_V4(17825792).octet[0]==192);
static_assert(PRIVATE_V4(IPV4_CAPACITY).octet[0]==0);
}
