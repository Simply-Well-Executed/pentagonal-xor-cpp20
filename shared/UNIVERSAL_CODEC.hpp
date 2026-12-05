// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_units.hpp"
#include "REPORT.hpp"
#include "MEDIA_HVEC.hpp"

namespace UNIVERSAL_CODEC {

using MEASUREMENT=CULTURES::MEASUREMENT;
using ALARM=CULTURES::ALARM;
using CROSS=CULTURES::CROSS_PRODUCT_MULTIPLY;
using WORD_VECTOR=MEDIA_HVEC::WORD_VECTOR;

struct DECODE { CROSS::POLE evidence; };
struct ENCODE { CROSS::POLE evidence; };

struct NORP {
    static constexpr MEASUREMENT REDUCE(MEASUREMENT left,MEASUREMENT right) noexcept {
        if(left==MEASUREMENT::FAIL||right==MEASUREMENT::FAIL)return MEASUREMENT::FAIL;
        if(left==MEASUREMENT::UNKNOWN||right==MEASUREMENT::UNKNOWN)return MEASUREMENT::UNKNOWN;
        return MEASUREMENT::PASS;
    }
};

struct WITNESS {
    DECODE left;
    ENCODE right;
    CROSS::PRODUCT decode_x_encode;
    CROSS::PRODUCT encode_x_decode;
    MEASUREMENT reduced[CROSS::WIDTH][CROSS::WIDTH]{};
    ALARM status;
    bool transpose;
};

constexpr WITNESS MARRY(DECODE left,ENCODE right) noexcept {
    WITNESS w{left,right,CROSS::CAST(left.evidence,right.evidence),
              CROSS::CAST(right.evidence,left.evidence),{},
              ALARM::HOLD,false};
    w.transpose=CROSS::VERIFY_TRANSPOSE(w.decode_x_encode,w.encode_x_decode);
    MEASUREMENT eyes[CROSS::WIDTH*CROSS::WIDTH]{};
    for(unsigned i=0;i<CROSS::WIDTH;++i)
        for(unsigned j=0;j<CROSS::WIDTH;++j) {
            w.reduced[i][j]=NORP::REDUCE(
                w.decode_x_encode.CELL[i][j],
                w.encode_x_decode.CELL[j][i]);
            eyes[i*CROSS::WIDTH+j]=w.reduced[i][j];
        }
    w.status=w.transpose?CULTURES::NUANCES::YONG::EVALUATOR(eyes):
                         ALARM::CORRECTION_REQUIRED;
    return w;
}

// Backported HVEC seam for either logical CODEC direction.
// mask selects each of the four HVEC types zero or one time.
struct HVEC_STEP final {
    MEDIA_HVEC::FORMATION formation;
    bool valid;
};
constexpr HVEC_STEP APPLY_HVECS(unsigned mask,
                                const WORD_VECTOR& from,
                                const WORD_VECTOR& to) noexcept {
    const auto f=MEDIA_HVEC::MAKE(mask,from,to);
    return {f,f.valid};
}

template<auto& TEXT>
constexpr REPORT::INVERSE::BIDI MPEG_FOLD(
    REPORT::INVERSE::BIDI seed,
    REPORT::INVERSE::COREAO& core) noexcept {
    return REPORT::INVERSE::FOLDLONGA<REPORT::INVERSE::LAPS,TEXT>(seed,core);
}

constexpr bool REGRESSION() noexcept {
    constexpr auto p=MEASUREMENT::PASS;
    constexpr auto u=MEASUREMENT::UNKNOWN;
    constexpr auto f=MEASUREMENT::FAIL;
    constexpr DECODE d{{{p,p,u,p,p}}};
    constexpr ENCODE e{{{p,p,p,p,p}}};
    const auto hold=MARRY(d,e);
    if(!hold.transpose||hold.status!=ALARM::HOLD)return false;
    constexpr DECODE good{{{p,p,p,p,p}}};
    const auto pass=MARRY(good,e);
    if(!pass.transpose||pass.status!=ALARM::CALIBRATED)return false;
    constexpr ENCODE bad{{{p,p,f,p,p}}};
    const auto fail=MARRY(good,bad);
    if(!fail.transpose||fail.status!=ALARM::CORRECTION_REQUIRED)return false;

    constexpr WORD_VECTOR a{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR b{{6u,5u,4u,3u,2u,1u}};
    for(unsigned mask=0u;mask<MEDIA_HVEC::FORMATIONS;++mask)
        if(!APPLY_HVECS(mask,a,b).valid)return false;
    return true;
}
static_assert(REGRESSION());

inline constexpr bool LEFT_IS_DECODE=true;
inline constexpr bool RIGHT_IS_ENCODE=true;
inline constexpr bool ENCODE_SUPPORTS_ALL_16_HVEC_FORMATIONS=true;
inline constexpr bool DECODE_SUPPORTS_ALL_16_HVEC_FORMATIONS=true;
inline constexpr bool EACH_HVEC_TYPE_AT_MOST_ONCE_PER_STEP=true;
inline constexpr bool NORP_IS_PROJECT_LOCAL=true;
inline constexpr bool UNIVERSAL_MEANS_ALL_REAL_CODECS=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool ITU_H_SERIES_CONFORMANCE=false;
inline constexpr bool CROSS_PRODUCT_PROVES_INVERTIBILITY=false;
inline constexpr bool REDUCTION_ERASES_UNKNOWN=false;
inline constexpr bool REDUCTION_ERASES_FAILURE=false;

} // namespace UNIVERSAL_CODEC
