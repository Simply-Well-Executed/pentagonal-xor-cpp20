// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON162.hpp"
#include "NUTMEG_BIOFIZZ_OSI.hpp"
// BIOFIZZ OSI R02: project layer designations, not standard wire protocols.
namespace pxor::nutmeg::biofizz_chromatids {
namespace T=talon162;
namespace L=talon_lace;
namespace O=biofizz_osi;
using Status=T::Status;
inline constexpr usize SPERM=O::SPERM::wire, OVUM=O::OVUM::wire,
    CHROMATIDS=T::bytes, CHROMOSOMES=32;
static_assert(SPERM==60&&OVUM==55&&CHROMATIDS==162&&CHROMOSOMES==32);
inline constexpr u64 idle=5;
struct Grant {u64 authority{},serial{},limb{};};
// Serialized reference model only: caller provides exclusive access and
// unique authority for this object lifetime. No atomics, hardware lock,
// ownership of a person, authentication or durable replay protection.
class CENTROMERE {
    L::Gate gate_{};
    u64 authority_{},serial_{},active_{idle};
public:
    constexpr CENTROMERE() noexcept=default;
    CENTROMERE(const CENTROMERE&)=delete;
    CENTROMERE& operator=(const CENTROMERE&)=delete;
    constexpr Status bind(u64 authority,const u8* gate,usize n) noexcept {
        L::A::head::State h{};
        if(!authority||!L::decode_gate(gate,n,h))return Status::REJECTED;
        if(authority_)return Status::HOLD;
        for(usize i=0;i<32;++i)gate_[i]=gate[i];
        authority_=authority;return Status::PASS;
    }
    constexpr Status acquire(u64 limb,Grant& out) noexcept {
        if(limb>=T::lanes)return Status::REJECTED;
        if(!authority_||active_!=idle||serial_==~0ULL)return Status::HOLD;
        ++serial_;active_=limb;out={authority_,serial_,limb};
        return Status::PASS;
    }
    constexpr bool owns(Grant g) const noexcept {
        return authority_!=0&&active_!=idle&&g.authority==authority_&&
            g.serial==serial_&&g.limb==active_;
    }
    // A grant permits checking only one 32-byte lane of the shared
    // SAPPHIRE162 frame. The framing octets remain separate.
    // A local match is NOT a complete SAPPHIRE witness.
    constexpr Status check(Grant g,const u8* lane,usize n) const noexcept {
        if(!owns(g)||!lane||n!=T::lane_bytes)return Status::REJECTED;
        for(usize i=0;i<T::lane_bytes;++i)
            if(lane[i]!=T::expected_byte(gate_.data(),g.limb*T::lane_bytes+i))
                return Status::REJECTED;
        return Status::PASS;
    }
    constexpr Status release(Grant g) noexcept {
        if(!owns(g))return Status::REJECTED;
        active_=idle;return Status::PASS;
    }
    // Full frame qualification is a distinct operation at quiescence.
    // No lane check, grant or release can substitute for it.
    constexpr Status complete(const u8* frame,usize n) const noexcept {
        if(!authority_||active_!=idle)return Status::HOLD;
        return T::admission(T::prove(gate_.data(),32,frame,n,T::bytes));
    }
};
constexpr bool fixture() noexcept {
    L::Gate gate{};T::Bus frame{};
    if(!L::encode_gate({T::region,17},gate)||!T::pack(gate.data(),32,frame))return false;
    CENTROMERE c;Grant g{},other{99,88,77};
    if(c.acquire(0,g)!=Status::HOLD||c.complete(frame.data(),162)!=Status::HOLD||
       c.bind(0,gate.data(),32)!=Status::REJECTED||
       c.bind(1,gate.data(),32)!=Status::PASS||
       c.bind(2,gate.data(),32)!=Status::HOLD||
       c.acquire(5,g)!=Status::REJECTED)return false;
    for(u64 i=0;i<5;++i){
        const Grant stale=g;
        if(c.acquire(i,g)!=Status::PASS||g.serial!=i+1||g.limb!=i||
           c.acquire((i+1)%5,other)!=Status::HOLD||
           other.authority!=99||other.serial!=88||other.limb!=77||
           c.owns(stale)||c.release(stale)!=Status::REJECTED||
           c.check(g,frame.data()+32*i,32)!=Status::PASS||
           c.check(g,frame.data()+32*i,31)!=Status::REJECTED||
           c.complete(frame.data(),162)!=Status::HOLD)return false;
        auto bad=frame;bad[32*i]^=1;
        if(c.check(g,bad.data()+32*i,32)!=Status::REJECTED||
           c.release(g)!=Status::PASS||c.release(g)!=Status::REJECTED)return false;
    }
    auto bad=frame;bad[161]^=1;
    return c.complete(frame.data(),162)==Status::PASS&&
           c.complete(bad.data(),162)==Status::REJECTED&&
           c.complete(frame.data(),161)==Status::REJECTED;
}
static_assert(fixture());
} // namespace pxor::nutmeg::biofizz_chromatids
