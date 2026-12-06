// SPDX-License-Identifier: 0BSD
#pragma once

// THAILONGA_KREBS C++20
// EXPLORATORY / LAB
//
// College-level biochemical source model reduced to conserved transformations.
// Project signal names are adapters only; they are not names for metabolites.
//
// Per acetyl-CoA turn of the canonical TCA/Krebs cycle:
//   acetyl-CoA + oxaloacetate -> citrate -> isocitrate
//   -> alpha-ketoglutarate -> succinyl-CoA -> succinate
//   -> fumarate -> malate -> oxaloacetate
// Net carrier output: 3 NADH, 1 FADH2, 1 GTP/ATP-equivalent, 2 CO2.
// Oxaloacetate is regenerated.
// NADH/FADH2 feed oxidative phosphorylation; most respiratory ATP is made
// there, not directly by the TCA cycle. The TCA cycle does not directly
// consume molecular oxygen.
//
// Repository topology remains authoritative:
// TING,TANG,PING,PONG,YING,YAN are six configurations; TONG is closure.

namespace SWE::THAILONGA_KREBS {

enum class Metabolite : unsigned char {
    oxaloacetate,
    citrate,
    isocitrate,
    alpha_ketoglutarate,
    succinyl_coa,
    succinate,
    fumarate,
    malate
};

enum class Reaction : unsigned char {
    condense_acetyl_coa,
    isomerize,
    oxidative_decarboxylation_1,
    oxidative_decarboxylation_2,
    substrate_level_phosphorylation,
    oxidize_succinate,
    hydrate_fumarate,
    oxidize_malate
};

struct Yield {
    unsigned nadh;
    unsigned fadh2;
    unsigned gtp_atp_equivalent;
    unsigned co2;
};

inline constexpr Yield PER_ACETYL_COA{3u,1u,1u,2u};

struct Step {
    Metabolite input;
    Metabolite output;
    Reaction reaction;
    Yield produced;
};

inline constexpr Step CYCLE[8] = {
    {Metabolite::oxaloacetate,Metabolite::citrate,
     Reaction::condense_acetyl_coa,{0,0,0,0}},
    {Metabolite::citrate,Metabolite::isocitrate,
     Reaction::isomerize,{0,0,0,0}},
    {Metabolite::isocitrate,Metabolite::alpha_ketoglutarate,
     Reaction::oxidative_decarboxylation_1,{1,0,0,1}},
    {Metabolite::alpha_ketoglutarate,Metabolite::succinyl_coa,
     Reaction::oxidative_decarboxylation_2,{1,0,0,1}},
    {Metabolite::succinyl_coa,Metabolite::succinate,
     Reaction::substrate_level_phosphorylation,{0,0,1,0}},
    {Metabolite::succinate,Metabolite::fumarate,
     Reaction::oxidize_succinate,{0,1,0,0}},
    {Metabolite::fumarate,Metabolite::malate,
     Reaction::hydrate_fumarate,{0,0,0,0}},
    {Metabolite::malate,Metabolite::oxaloacetate,
     Reaction::oxidize_malate,{1,0,0,0}}
};

constexpr Yield SUM() noexcept {
    Yield y{};
    for(const auto& s:CYCLE) {
        y.nadh+=s.produced.nadh;
        y.fadh2+=s.produced.fadh2;
        y.gtp_atp_equivalent+=s.produced.gtp_atp_equivalent;
        y.co2+=s.produced.co2;
    }
    return y;
}

constexpr bool CLOSED() noexcept {
    for(unsigned i=0;i<7u;++i)
        if(CYCLE[i].output!=CYCLE[i+1].input) return false;
    return CYCLE[7].output==CYCLE[0].input;
}

// THAILONGA reduction: preserve the eight biochemical reactions while
// projecting their functions into the repository's established six-state
// ring. Multiple biochemical steps may share a project signal; projection
// never replaces the source chemistry.
enum class Signal : unsigned char { TING,TANG,PING,PONG,YING,YAN,TONG };

struct Projection {
    Signal signal;
    Reaction reaction;
};

inline constexpr Projection THAILONGA[8] = {
    {Signal::TING, Reaction::condense_acetyl_coa},
    {Signal::TANG, Reaction::isomerize},
    {Signal::PING, Reaction::oxidative_decarboxylation_1},
    {Signal::PONG, Reaction::oxidative_decarboxylation_2},
    {Signal::YING, Reaction::substrate_level_phosphorylation},
    {Signal::YAN,  Reaction::oxidize_succinate},
    {Signal::TING, Reaction::hydrate_fumarate},
    {Signal::TANG, Reaction::oxidize_malate}
};

struct RespirationLedger {
    Yield tca;
    unsigned carrier_electron_pairs;
    bool oxaloacetate_regenerated;
    bool carriers_feed_oxidative_phosphorylation;
    Signal closure;
};

constexpr RespirationLedger RESPIRATION() noexcept {
    const auto y=SUM();
    return {
        y,
        y.nadh+y.fadh2,
        CLOSED(),
        true,
        Signal::TONG
    };
}

static_assert(CLOSED());
static_assert(SUM().nadh==3u);
static_assert(SUM().fadh2==1u);
static_assert(SUM().gtp_atp_equivalent==1u);
static_assert(SUM().co2==2u);
static_assert(RESPIRATION().carrier_electron_pairs==4u);
static_assert(RESPIRATION().closure==Signal::TONG);

inline constexpr bool TCA_DIRECTLY_CONSUMES_OXYGEN=false;
inline constexpr bool MOST_RESPIRATORY_ATP_IS_DIRECT_TCA_OUTPUT=false;
inline constexpr bool SIGNAL_NAMES_ARE_BIOCHEMICAL_METABOLITES=false;
inline constexpr bool TONG_IS_SEVENTH_CONFIGURATION=false;

} // namespace SWE::THAILONGA_KREBS
