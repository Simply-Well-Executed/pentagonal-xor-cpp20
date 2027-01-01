// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RASTER23D_CPU_SHADER.hpp"
namespace GLONASS::VERTEX23D::SPLENDID {
using U=YAGI::U;
struct ANCHOR { unsigned resolution; U yaw; };
inline constexpr ANCHOR WITNESSES[3]={{16,16},{32,39},{64,9000123}};
inline constexpr U ECLINE=WITNESSES[2].yaw+3*WITNESSES[0].yaw-3*WITNESSES[1].yaw;
enum class STYLE:unsigned { REALISM=1,CHIBIFORM_FACE,CHIBIFORM_SILHOUETTE };
struct PROFILE {
 STYLE style=STYLE::REALISM;
 unsigned resolution=8;
 U raw_yaw=ECLINE;
 unsigned phase=54;
 // Display scale is an independent presentation choice, not inferred from yaw.
 unsigned display_n=1,display_d=1;
 bool awaits_native=true;
};
constexpr bool SELECT(STYLE style,PROFILE& out) noexcept {
 switch(style){
 case STYLE::REALISM:out={style,8,ECLINE,54,1,1,true};return true;
 case STYLE::CHIBIFORM_FACE:out={style,8,0,0,1,2,true};return true;
 case STYLE::CHIBIFORM_SILHOUETTE:out={style,8,12,12,1,2,true};return true;
 default:return false;
 }
}
constexpr bool FACE_OPTIMUM(unsigned phase) noexcept {
 return phase<360&&(phase<=11||phase>=349);
}
constexpr bool SILHOUETTE_OPTIMUM(unsigned phase) noexcept {
 return phase<360&&phase%90==12;
}
// Exact measured GEO-01 normalized mean residuals, denominator 12288.
// Face residual includes silhouette. These are historical observations,
// not native renderer results or assertions about perceptual realism.
struct RESIDUAL { unsigned silhouette,face; };
inline constexpr unsigned RESIDUAL_DENOMINATOR=12288;
inline constexpr RESIDUAL REALISM_GEO01{1017,1279};
inline constexpr RESIDUAL CHIBIFORM_FACE_GEO01{619,774};
inline constexpr unsigned CHIBIFORM_SILHOUETTE_GEO01=607;
// Raw phase metadata remains separate from rational camera coefficients.
// No implicit approximation of 54 or 12 degrees.
constexpr bool VALID(PROFILE p) noexcept {
 PROFILE expected{};
 return SELECT(p.style,expected)&&p.resolution==expected.resolution&&
 p.raw_yaw==expected.raw_yaw&&p.phase==expected.phase&&
 p.display_n==expected.display_n&&p.display_d==expected.display_d&&p.awaits_native;
}
static_assert(ECLINE==9000054&&ECLINE%360==54);
static_assert(FACE_OPTIMUM(0)&&SILHOUETTE_OPTIMUM(12));
}
