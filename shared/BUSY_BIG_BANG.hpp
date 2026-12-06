// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIG_BANG_THEORY.hpp"
#include "SLOPPY_BIG_BANG.hpp"
#include "THE_ORIGINAL_BIG_BANG_MODEL.hpp"
#include "GAMETES_BIG_BANG.hpp"
#include "CELLULAR_RESTORATION.hpp"
#include "NICE_BIG_BANG.hpp"
#include "JIGGY_BIG_BANG.hpp"
#include "PYRAMID_BIG_BANG.hpp"

// BUSY_BIG_BANG / PARTICLE_PHYSICS_SIMULATOR C++20
// Integration/orchestration laboratory over the project's established Big Bang
// siblings plus a SEAL^3 binary hypercube projection.
//
// Scientific boundary: this is NOT a precision particle-physics engine. It has
// no Standard Model Lagrangian, quantum fields, scattering amplitudes, detector
// response, SI calibration, or experimental particle data. "Particle" below is
// a project-local routed state witness.
//
// SEAL authority remains diaery/accessible_seals.hpp:
// 2 roots * 2 branches * 5 pages * 4 terminals = 80 reachable action cells.
// The binary SEAL^3 projection here is a separate 3-axis/8-vertex topology;
// it does not rename or flatten those 80 canonical accessibility cells.
namespace BUSY_BIG_BANG {

enum class AXIS : unsigned char { SEAL=0u, SEAL_OF_SEAL=1u, SEAL_OF_SEAL_OF_SEAL=2u };

struct HYPERCUBE_VERTEX {
    unsigned bits;
    constexpr bool valid() const noexcept { return bits<8u; }
    constexpr bool axis(AXIS a) const noexcept {
        return ((bits>>static_cast<unsigned>(a))&1u)!=0u;
    }
};

constexpr HYPERCUBE_VERTEX FLIP(HYPERCUBE_VERTEX v,AXIS a) noexcept {
    return {v.bits^(1u<<static_cast<unsigned>(a))};
}

constexpr bool HYPERCUBE_CONTRACT() noexcept {
    for(unsigned v=0u;v<8u;++v) {
        const HYPERCUBE_VERTEX source{v};
        if(!source.valid())return false;
        for(unsigned a=0u;a<3u;++a) {
            const auto axis=static_cast<AXIS>(a);
            if(FLIP(FLIP(source,axis),axis).bits!=source.bits)return false;
        }
    }
    return true;
}
static_assert(HYPERCUBE_CONTRACT());

enum class BIG_BANG : unsigned char {
    STELLAR,
    SLOPPY,
    ORIGINAL,
    GAMETES,
    CELLULAR_RESTORATION,
    NICE,
    JIGGY,
    PYRAMID
};
inline constexpr unsigned BIG_BANG_COUNT=8u;

struct PARTICLE {
    BIG_BANG source;
    HYPERCUBE_VERTEX seal3;
    unsigned long long tick;
    bool observed;
    bool invariant;
};

struct FRAME {
    PARTICLE particle[BIG_BANG_COUNT];
    unsigned count;
    bool framed;
    bool provenance_preserved;
};

// "Frame" is an audit envelope inspired by the general engineering idea of
// framing. It is NOT an ISO/IEC 13239 HDLC frame and claims no HDLC conformance.
constexpr FRAME SIMULATE() noexcept {
    constexpr auto original=THE_ORIGINAL_BIG_BANG_MODEL::OBSERVE(
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.sloppy,
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.a,
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.b,
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.c,
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.tick);

    constexpr auto stellar=BIG_BANG_THEORY::OBSERVE(
        BIG_BANG_THEORY::STAR{1,1,1,1,BIG_BANG_THEORY::STAR_STATE::PROTOSTAR});
    constexpr auto sloppy=SLOPPY_BIG_BANG::DISCOVER_5D(
        THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.sloppy);
    constexpr auto gametes=GAMETES_BIG_BANG::EXAMPLE_OUTCOMES;
    constexpr auto cellular=SWE::BIOLOGY::CELLULAR_RESTORATION::EXAMPLE;
    constexpr auto nice=NICE_BIG_BANG::EXAMPLE;
    constexpr auto jiggy=JIGGY_BIG_BANG::EXAMPLE;
    constexpr auto pyramid=PYRAMID_BIG_BANG::EXAMPLE;

    FRAME out{{},BIG_BANG_COUNT,true,true};
    out.particle[0]={BIG_BANG::STELLAR,{0u},0u,stellar.observed,
                     stellar.ignition_candidate};
    out.particle[1]={BIG_BANG::SLOPPY,{1u},1u,true,
                     sloppy.witness_valid&&sloppy.roundtrip_identity};
    out.particle[2]={BIG_BANG::ORIGINAL,{2u},2u,true,
                     original.lock_step&&original.time.synchronized};
    out.particle[3]={BIG_BANG::GAMETES,{3u},3u,true,
                     gametes.four_outcomes&&gametes.provenance_preserved};
    out.particle[4]={BIG_BANG::CELLULAR_RESTORATION,{4u},4u,true,
                     cellular.source_restored&&cellular.provenance_preserved};
    out.particle[5]={BIG_BANG::NICE,{5u},5u,true,nice.invariant};
    out.particle[6]={BIG_BANG::JIGGY,{6u},6u,true,jiggy.all_preserved};
    out.particle[7]={BIG_BANG::PYRAMID,{7u},7u,true,pyramid.restored};

    for(unsigned i=0u;i<BIG_BANG_COUNT;++i) {
        if(!out.particle[i].seal3.valid()||!out.particle[i].observed)
            out.framed=false;
        if(static_cast<unsigned>(out.particle[i].source)!=i)
            out.provenance_preserved=false;
    }
    return out;
}

constexpr auto EXAMPLE=SIMULATE();
static_assert(EXAMPLE.count==BIG_BANG_COUNT);
static_assert(EXAMPLE.framed);
static_assert(EXAMPLE.provenance_preserved);
static_assert(EXAMPLE.particle[0].seal3.bits==0u);
static_assert(EXAMPLE.particle[7].seal3.bits==7u);

struct PARTICLE_PHYSICS_SIMULATOR {
    constexpr FRAME run() const noexcept { return SIMULATE(); }
};

constexpr PARTICLE_PHYSICS_SIMULATOR SIMULATOR{};
constexpr auto PARTICLE_REPORT=SIMULATOR.run();
static_assert(PARTICLE_REPORT.framed&&PARTICLE_REPORT.provenance_preserved);

// Provenance and scientific guardrails.
inline constexpr unsigned CANONICAL_ACCESSIBLE_SEAL_CELLS=80u;
inline constexpr unsigned BINARY_SEAL3_VERTICES=8u;
inline constexpr bool BINARY_SEAL3_EQUALS_CANONICAL_ACCESSIBILITY_SEALS=false;
inline constexpr bool PARTICLE_IS_STANDARD_MODEL_PARTICLE=false;
inline constexpr bool SIMULATOR_IS_PRECISION_PARTICLE_PHYSICS=false;
inline constexpr bool HAS_QUANTUM_FIELD_THEORY=false;
inline constexpr bool HAS_STANDARD_MODEL_LAGRANGIAN=false;
inline constexpr bool HAS_COLLIDER_OR_DETECTOR_DATA=false;
inline constexpr bool FRAME_IS_HDLC_CONFORMANT=false;
inline constexpr bool FINITE_SIMULATION_PROVES_PHYSICAL_LAW=false;
inline constexpr bool SIMULATION_PROVES_P_EQUALS_NP=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace BUSY_BIG_BANG

namespace PARTICLE_PHYSICS_SIMULATOR {
using MODEL=BUSY_BIG_BANG::PARTICLE_PHYSICS_SIMULATOR;
inline constexpr MODEL CXX20{};
} // namespace PARTICLE_PHYSICS_SIMULATOR
