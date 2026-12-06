// SPDX-License-Identifier: 0BSD
#pragma once
#include "ISOLATED_PIPI.hpp"

// PUNNET_GAMMA_MMMS_COREAO_PIPI C++20
// Project-local computational nesting:
// PUNNET { GAMMA [ Mm/Ms ( COREAO { PiPi } ) ] }.
// "Punnet" here is 2x2 crossing geometry only, not a biological inheritance claim.
// Mm/Ms are newly established lane labels in this model, not imported scientific terms.
namespace PUNNET_GAMMA_MMMS_COREAO_PIPI {

namespace PIPI=ISOLATED_PIPI;

struct COREAO {
    PIPI::RECEIPT pipi;
    constexpr bool admitted() const noexcept {
        return pipi.isolated&&pipi.restored&&pipi.transpose&&
               pipi.evidence_status==PIPI::ALARM::CALIBRATED;
    }
};

enum class LANE : unsigned char { Mm, Ms };

struct GAMMA_PAIRING {
    LANE lane;
    COREAO coreao;
    unsigned source_witness;

    constexpr bool admitted() const noexcept {
        return source_witness!=0u&&coreao.admitted();
    }
};

struct MmMs {
    GAMMA_PAIRING Mm;
    GAMMA_PAIRING Ms;

    constexpr bool distinct() const noexcept {
        return Mm.lane==LANE::Mm&&Ms.lane==LANE::Ms&&
               Mm.source_witness!=Ms.source_witness;
    }
    constexpr bool admitted() const noexcept {
        return distinct()&&Mm.admitted()&&Ms.admitted();
    }
};

struct GAMMA {
    MmMs pairings;
    constexpr bool admitted() const noexcept {
        return pairings.admitted();
    }
};

struct PUNNET_CELL {
    const GAMMA_PAIRING* row;
    const GAMMA_PAIRING* column;
    bool valid;
};

struct PUNNET {
    GAMMA gamma;
    PUNNET_CELL cell[4];
    bool wrapped;

    constexpr bool admitted() const noexcept {
        if(!wrapped||!gamma.admitted())return false;
        for(const auto& x:cell)
            if(!x.valid||x.row==nullptr||x.column==nullptr||
               !x.row->admitted()||!x.column->admitted())return false;
        return true;
    }
};

constexpr PUNNET WRAP(GAMMA gamma) noexcept {
    if(!gamma.admitted())return {gamma,{},false};
    const auto* mm=&gamma.pairings.Mm;
    const auto* ms=&gamma.pairings.Ms;
    return {gamma,{{
        {mm,mm,true},
        {mm,ms,true},
        {ms,mm,true},
        {ms,ms,true}
    }},true};
}

constexpr auto P=PIPI::MEASUREMENT::PASS;
constexpr PIPI::SOURCE MM_SOURCE{17,29,{{P,P,P,P,P}}};
constexpr PIPI::SOURCE MS_SOURCE{31,43,{{P,P,P,P,P}}};

constexpr COREAO MM_COREAO{PIPI::OBSERVE(MM_SOURCE)};
constexpr COREAO MS_COREAO{PIPI::OBSERVE(MS_SOURCE)};

constexpr GAMMA EXAMPLE_GAMMA{{
    {LANE::Mm,MM_COREAO,1u},
    {LANE::Ms,MS_COREAO,2u}
}};
constexpr auto EXAMPLE=WRAP(EXAMPLE_GAMMA);

static_assert(MM_COREAO.admitted()&&MS_COREAO.admitted());
static_assert(EXAMPLE.gamma.pairings.distinct());
static_assert(EXAMPLE.admitted());
static_assert(EXAMPLE.cell[0].row->lane==LANE::Mm&&
              EXAMPLE.cell[0].column->lane==LANE::Mm);
static_assert(EXAMPLE.cell[1].row->lane==LANE::Mm&&
              EXAMPLE.cell[1].column->lane==LANE::Ms);
static_assert(EXAMPLE.cell[2].row->lane==LANE::Ms&&
              EXAMPLE.cell[2].column->lane==LANE::Mm);
static_assert(EXAMPLE.cell[3].row->lane==LANE::Ms&&
              EXAMPLE.cell[3].column->lane==LANE::Ms);

inline constexpr bool COREAO_OWNS_PIPI=false;
inline constexpr bool GAMMA_MUTATES_PIPI_SOURCE=false;
inline constexpr bool MM_EQUALS_MS=false;
inline constexpr bool PUNNET_ERASES_PAIRING_PROVENANCE=false;
inline constexpr bool COMPUTATIONAL_PUNNET_IS_MENDELIAN_GENETICS=false;
inline constexpr bool NESTING_PROVES_P_EQUALS_NP=false;

} // namespace PUNNET_GAMMA_MMMS_COREAO_PIPI
