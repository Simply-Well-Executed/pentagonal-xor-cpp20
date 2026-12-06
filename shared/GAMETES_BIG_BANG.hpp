// SPDX-License-Identifier: 0BSD
#pragma once
#include "OBSERVATION.hpp"

// GAMETES_BIG_BANG C++20
// Educational chromosome-contribution crossing with explicit provenance.
// "BIG_BANG" means combinatorial 2x2 expansion here, not cosmology.
// This simplified X/Y model is not a complete model of biological sex or gender.
namespace GAMETES_BIG_BANG {

enum class CHROMOSOME : unsigned char { X, Y };
enum class PROVENANCE : unsigned char { KNOWN, CANDIDATE, UNKNOWN };

struct GAMETE {
    CHROMOSOME chromosome;
    PROVENANCE provenance;
    unsigned source_witness;
};

struct SOURCE {
    GAMETE row[2];
    GAMETE column[2];
};

struct CELL {
    GAMETE row;
    GAMETE column;
};

struct OBSERVATION_RESULT {
    CELL cell[4];
    bool provenance_preserved;
    bool four_outcomes;
};

constexpr OBSERVATION_RESULT OBSERVE(SOURCE s) noexcept {
    OBSERVATION_RESULT out{{
        {s.row[0],s.column[0]},
        {s.row[0],s.column[1]},
        {s.row[1],s.column[0]},
        {s.row[1],s.column[1]}
    },true,true};
    for(const auto& x:out.cell)
        if(x.row.source_witness==0u||x.column.source_witness==0u)
            out.provenance_preserved=false;
    return out;
}

constexpr bool SAME_GAMETE(const GAMETE& a,const GAMETE& b) noexcept {
    return a.chromosome==b.chromosome&&a.provenance==b.provenance&&
           a.source_witness==b.source_witness;
}
constexpr bool SAME_SOURCE(const SOURCE& a,const SOURCE& b) noexcept {
    return SAME_GAMETE(a.row[0],b.row[0])&&SAME_GAMETE(a.row[1],b.row[1])&&
           SAME_GAMETE(a.column[0],b.column[0])&&
           SAME_GAMETE(a.column[1],b.column[1]);
}
constexpr bool SAME_OBSERVATION(
    const OBSERVATION_RESULT& a,const OBSERVATION_RESULT& b) noexcept {
    if(a.provenance_preserved!=b.provenance_preserved||
       a.four_outcomes!=b.four_outcomes)return false;
    for(unsigned i=0;i<4u;++i)
        if(!SAME_GAMETE(a.cell[i].row,b.cell[i].row)||
           !SAME_GAMETE(a.cell[i].column,b.cell[i].column))return false;
    return true;
}

// Individualized BiDi for this source: swap each two-lane axis, then restore it.
// The returned value is the restored source required by OBSERVATION.
constexpr SOURCE BIDI_TO_SOURCE(SOURCE s) noexcept {
    const auto r0=s.row[0]; s.row[0]=s.row[1]; s.row[1]=r0;
    const auto c0=s.column[0]; s.column[0]=s.column[1]; s.column[1]=c0;
    const auto r1=s.row[0]; s.row[0]=s.row[1]; s.row[1]=r1;
    const auto c1=s.column[0]; s.column[0]=s.column[1]; s.column[1]=c1;
    return s;
}

// Isolated Pi is one involutive lane swap. OBSERVATION applies this same
// operation twice, therefore PiPi restores the source without a frozen reset.
constexpr SOURCE PI(SOURCE s) noexcept {
    const auto r=s.row[0]; s.row[0]=s.row[1]; s.row[1]=r;
    const auto c=s.column[0]; s.column[0]=s.column[1]; s.column[1]=c;
    return s;
}

struct OBSERVER {
    constexpr OBSERVATION_RESULT operator()(SOURCE s) const noexcept {
        return OBSERVE(s);
    }
};
struct BIDI {
    constexpr SOURCE operator()(SOURCE s) const noexcept {
        return BIDI_TO_SOURCE(s);
    }
};
struct PI_OPERATOR {
    constexpr SOURCE operator()(SOURCE s) const noexcept {
        return PI(s);
    }
};
struct EQUAL {
    constexpr bool operator()(const SOURCE& a,const SOURCE& b) const noexcept {
        return SAME_SOURCE(a,b);
    }
    constexpr bool operator()(
        const OBSERVATION_RESULT& a,const OBSERVATION_RESULT& b) const noexcept {
        return SAME_OBSERVATION(a,b);
    }
};

inline constexpr unsigned TEST_LAPS=999u;
inline constexpr unsigned VALID_LAPS=99999u;

constexpr GAMETE ROW_X0{CHROMOSOME::X,PROVENANCE::KNOWN,1u};
constexpr GAMETE ROW_X1{CHROMOSOME::X,PROVENANCE::KNOWN,1u};
constexpr GAMETE COLUMN_X{CHROMOSOME::X,PROVENANCE::CANDIDATE,2u};
constexpr GAMETE COLUMN_Y{CHROMOSOME::Y,PROVENANCE::CANDIDATE,2u};
constexpr SOURCE EXAMPLE{{ROW_X0,ROW_X1},{COLUMN_X,COLUMN_Y}};

constexpr auto TEST_999=
    OBSERVATION::EVOLVE<TEST_LAPS>(EXAMPLE,OBSERVER{},BIDI{},PI_OPERATOR{},EQUAL{});
static_assert(TEST_999.stable&&TEST_999.completed==TEST_LAPS);
static_assert(TEST_999.status==OBSERVATION::STATUS::TEST_OBSERVATION);

// Gate the full project validation behind the successful 999-lap observation.
constexpr bool TEST_GATE=
    TEST_999.stable&&TEST_999.bidi_restored_source&&
    TEST_999.pipi_restored_source&&TEST_999.completed==TEST_LAPS;

constexpr auto VALID_99999=[]() constexpr {
    if constexpr(TEST_GATE)
        return OBSERVATION::EVOLVE<VALID_LAPS>(
            EXAMPLE,OBSERVER{},BIDI{},PI_OPERATOR{},EQUAL{});
    else
        return OBSERVATION::RECEIPT{
            VALID_LAPS,0u,false,false,false,
            OBSERVATION::STATUS::INVALID_OBSERVATION};
}();

static_assert(VALID_99999.stable&&VALID_99999.completed==VALID_LAPS);
static_assert(VALID_99999.status==OBSERVATION::STATUS::VALID_OBSERVATION);

constexpr auto EXAMPLE_OUTCOMES=OBSERVE(EXAMPLE);
static_assert(EXAMPLE_OUTCOMES.four_outcomes);
static_assert(EXAMPLE_OUTCOMES.provenance_preserved);
static_assert(EXAMPLE_OUTCOMES.cell[0].row.chromosome==CHROMOSOME::X&&
              EXAMPLE_OUTCOMES.cell[0].column.chromosome==CHROMOSOME::X);
static_assert(EXAMPLE_OUTCOMES.cell[1].row.chromosome==CHROMOSOME::X&&
              EXAMPLE_OUTCOMES.cell[1].column.chromosome==CHROMOSOME::Y);

inline constexpr bool INPUT_IS_FROZEN=false;
inline constexpr bool GAMETE_IS_A_PERSON=false;
inline constexpr bool CHROMOSOME_PAIR_DETERMINES_GENDER=false;
inline constexpr bool XY_MODEL_COVERS_ALL_SEX_DEVELOPMENT=false;
inline constexpr bool PUNNET_PROBABILITY_PROVES_PARENTAGE=false;
inline constexpr bool BIG_BANG_IS_COSMOLOGY=false;
inline constexpr bool OBSERVATION_PROVES_CAUSATION=false;
inline constexpr bool OBSERVATION_PROVES_P_EQUALS_NP=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace GAMETES_BIG_BANG
