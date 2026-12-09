// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_NATIVE_SAVE.hpp"
#include "../NETWORK_PRIME_INTEGRITY.hpp"

// A09: bind actual native OPTIMAL receipts, not caller-asserted success.
// Version 2 OPTIMAL payload contains game state, NOT a TOPAZ prime registry.
// Consequently its receipt cannot acknowledge a TOPAZ checkpoint.
namespace NETWORK_PRIME::INTEGRITY_ROLLUP::GLONASS::CLEO::TOPAZ::THAIZARKEEPERS::NATIVE_RECEIPT {
    namespace N=::DAVINCI::OPTIMAL::NATIVE_SAVE;
    namespace P=::DAVINCI::OPTIMAL::PERSISTENCE;
    namespace A=ACK_CUSTODY;
    enum class SCOPE { OPTIMAL_V2_GAME, TOPAZ_CHECKPOINT };
    enum class STATUS { REJECTED, NATIVE_FAILED, IDENTITY_CONFLICT,
        READBACK_FAILED, DURABILITY_HOLD, PAYLOAD_SCOPE_HOLD };
    struct RESULT {
        N::REPORT native;
        STATUS status=STATUS::REJECTED;
        SCOPE scope=SCOPE::OPTIMAL_V2_GAME;
        A::STATUS acknowledgement=A::STATUS::PENDING;
        A::EVIDENCE stage=A::EVIDENCE::UNKNOWN;
        A::EVIDENCE flush=A::EVIDENCE::UNKNOWN;
        A::EVIDENCE publication=A::EVIDENCE::UNKNOWN;
        A::EVIDENCE readback=A::EVIDENCE::UNKNOWN;
        A::EVIDENCE provenance=A::EVIDENCE::UNKNOWN;
        A::EVIDENCE durability=A::EVIDENCE::UNKNOWN;
    };
    static_assert(sizeof(P::U)==8);
    // Exact widening, never truncate a LONGA to native V2 identifiers.
    inline void widen(P::U value,A::LIMB& low,A::LIMB& high) noexcept {
        low.word=static_cast<A::U32>(value);
        high.word=static_cast<A::U32>(value>>32);
        high.next=nullptr;
        low.next=high.word?&high:nullptr;
    }
    // Exclusive caller custody; trusted private directory and immutable
    // request/prior throughout. Does not clear game or TOPAZ pending state.
    inline RESULT SAVE(const wchar_t* dir,const P::RECORD& prior,
        const P::REQUEST& request,SCOPE requested_scope,
        const A::LIMB* requested_generation,const A::LIMB* live_revision,
        A::INFINITILONGA_BUDGET& budget) noexcept {
        RESULT out;
        if(requested_scope!=SCOPE::OPTIMAL_V2_GAME){
            out.status=STATUS::PAYLOAD_SCOPE_HOLD;return out;
        }
        const auto decoded=P::DECODE(request.bytes);
        if(request.status!=P::SAVE_STATUS::READY_TO_WRITE||!decoded.valid||
            !P::VALID(prior)||!decoded.record.snapshot.AlwaysSave||
            decoded.record.snapshot.revision!=request.revision)return out;
        const auto canonical=P::ENCODE(decoded.record);
        if(!N::EQUAL(canonical,request.bytes))return out;
        const auto lineage=decoded.record.channels.lineage;
        const auto serial=decoded.record.channels.serial;
        if(!lineage||!serial||!request.revision||
            lineage!=prior.channels.lineage)return out;
        A::LIMB gen,genhi,rev,revhi;
        widen(serial,gen,genhi);widen(request.revision,rev,revhi);
        int order=0;
        auto s=A::inspect(requested_generation,budget);
        if(s!=A::STATUS::PENDING){out.acknowledgement=s;return out;}
        s=A::inspect(live_revision,budget);
        if(s!=A::STATUS::PENDING){out.acknowledgement=s;return out;}
        s=A::compare(&gen,requested_generation,budget,order);
        if(s!=A::STATUS::PENDING){out.acknowledgement=s;return out;}
        if(order){out.status=STATUS::IDENTITY_CONFLICT;return out;}
        s=A::compare(&rev,live_revision,budget,order);
        if(s!=A::STATUS::PENDING){out.acknowledgement=s;return out;}
        if(order){out.status=STATUS::IDENTITY_CONFLICT;return out;}
        // Actual native execution is the source of the report.
        out.native=N::STORE::COMMIT(dir,prior,request);
        if(out.native.status!=N::STATUS::COMMITTED){
            out.status=STATUS::NATIVE_FAILED;return out;
        }
        if(out.native.lineage!=lineage||out.native.serial!=serial||
            out.native.revision!=request.revision||out.native.os_error!=0){
            out.status=STATUS::IDENTITY_CONFLICT;return out;
        }
        out.stage=A::EVIDENCE::VERIFIED;
        out.flush=A::EVIDENCE::VERIFIED;
        out.publication=A::EVIDENCE::VERIFIED;
        N::PATH published;P::S::FLAT disk;DWORD error=0;
        if(!N::NAME(published,dir,lineage,serial,L".state")||
            !N::READ(published,disk,error)||!N::EQUAL(disk,request.bytes)){
            out.status=STATUS::READBACK_FAILED;return out;
        }
        out.readback=A::EVIDENCE::VERIFIED;
        // Identity binding is not authenticated provenance or device
        // power-loss qualification. Leave both UNKNOWN.
        A::RECEIPT receipt;
        receipt.generation=&gen;receipt.revision=&rev;
        receipt.stage=out.stage;receipt.flush=out.flush;
        receipt.publication=out.publication;receipt.readback=out.readback;
        receipt.provenance=out.provenance;receipt.durability=out.durability;
        // No ACK::commit call: this payload has the wrong scope for TOPAZ,
        // even if future independent durability evidence becomes available.
        out.acknowledgement=A::qualified(receipt)
            ? A::STATUS::CONFLICT : A::STATUS::EVIDENCE_MISSING;
        out.status=STATUS::DURABILITY_HOLD;
        return out;
    }
    constexpr bool default_fixture() noexcept {
        RESULT r;
        return r.acknowledgement==A::STATUS::PENDING&&
            r.durability==A::EVIDENCE::UNKNOWN&&
            r.provenance==A::EVIDENCE::UNKNOWN&&
            r.scope==SCOPE::OPTIMAL_V2_GAME;
    }
    static_assert(default_fixture());
}
// Native execution, authenticated provenance, independent power-loss
// qualification, pointer-free TOPAZ payload and its own ACK binding HOLD.
