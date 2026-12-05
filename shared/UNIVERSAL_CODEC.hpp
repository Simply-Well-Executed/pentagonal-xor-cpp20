// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_units.hpp"
#include "REPORT.hpp"

// UNIVERSAL_CODEC: project-local bidirectional evidence codec.
// LEFT=DECODE, RIGHT=ENCODE. Cross-product evidence is reduced without
// converting UNKNOWN or FAIL into PASS. This is not a universal real-world
// media codec and does not claim MPEG conformance.
namespace UNIVERSAL_CODEC {

using MEASUREMENT=CULTURES::MEASUREMENT;
using ALARM=CULTURES::ALARM;
using CROSS=CULTURES::CROSS_PRODUCT_MULTIPLY;

struct DECODE { CROSS::POLE evidence; };
struct ENCODE { CROSS::POLE evidence; };

struct NORP {
    static constexpr MEASUREMENT REDUCE(MEASUREMENT left,MEASUREMENT right) noexcept {
        // Evidence-preserving NORP reduction:
        // contradiction dominates, uncertainty survives, only PASS+PASS passes.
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
    WITNESS w{left,right,
              CROSS::CAST(left.evidence,right.evidence),
              CROSS::CAST(right.evidence,left.evidence),
              {},ALARM::HOLD,false};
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

// Existing nine-stage bidirectional fold adapter. "MPEG" is a project nickname
// for this integration seam only; REPORT::INVERSE::FOLDLONGA is not MPEG.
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
    return fail.transpose&&fail.status==ALARM::CORRECTION_REQUIRED;
}
static_assert(REGRESSION());

inline constexpr bool LEFT_IS_DECODE=true;
inline constexpr bool RIGHT_IS_ENCODE=true;
inline constexpr bool NORP_IS_PROJECT_LOCAL=true;
inline constexpr bool UNIVERSAL_MEANS_ALL_REAL_CODECS=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool CROSS_PRODUCT_PROVES_INVERTIBILITY=false;
inline constexpr bool REDUCTION_ERASES_UNKNOWN=false;
inline constexpr bool REDUCTION_ERASES_FAILURE=false;

} // namespace UNIVERSAL_CODEC
