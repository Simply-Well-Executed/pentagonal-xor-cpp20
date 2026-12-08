// SPDX-License-Identifier: 0BSD
#pragma once
#include "REELNATIVE_MULTIPLEX.hpp"
#include "REELNATIVE_OPTICAL.hpp"
#include "NEVERNOTDIE.hpp"

namespace northsouthwesteast {
namespace M = REELNATIVE_MULTIPLEX;
namespace O = REELNATIVE_OPTICAL;
using U = unsigned long long;

// Three faces: spatial X/Y, temporal slots, independent physical carriers.
// Four cardinal directions are spatial navigation, not four physical faces.
enum class DIRECTION {NORTH,SOUTH,WEST,EAST};
struct PYRAMID {
 M::RASTER carrier, source;
 U carrier_fps, source_fps, physical_carriers;
 U aggregate_bps, reel_bps;
};
struct WITNESS {
 M::PACK spatial;
 U temporal, temporal_airgap, spectral;
 U geometric_channels, supported_channels;
 U supported_bps, bandwidth_airgap;
 bool valid;
};
constexpr WITNESS COREAO(PYRAMID p) noexcept {
 auto s=M::SNOWCRASH(p.carrier,p.source);
 if(!s.valid||!p.source_fps||!p.carrier_fps||
    !p.physical_carriers||!p.reel_bps)return {};
 U t=p.carrier_fps/p.source_fps;
 auto c=M::PERPLEX({s.channels,t,p.physical_carriers});
 if(!c.valid)return {};
 U budget=p.aggregate_bps/p.reel_bps;
 U admitted=c.channels<budget?c.channels:budget;
 // admitted <= budget implies the multiplication fits.
 U used=admitted*p.reel_bps;
 return {s,t,p.carrier_fps%p.source_fps,p.physical_carriers,
         c.channels,admitted,used,p.aggregate_bps-used,true};
}
struct ROUTE {
 U x,y,phase,carrier;
 bool valid;
};
constexpr ROUTE YIN(PYRAMID p,U id) noexcept {
 auto w=COREAO(p);
 if(!w.valid||id>=w.geometric_channels)return {};
 auto r=M::BiDiBonding_YIN({w.spatial.channels,w.temporal,w.spectral},id);
 if(!r.valid)return {};
 return {r.spatial%w.spatial.x,r.spatial/w.spatial.x,
         r.temporal,r.spectral,true};
}
constexpr M::ADDRESS YAN(PYRAMID p,ROUTE r) noexcept {
 auto w=COREAO(p);
 if(!w.valid||!r.valid||r.x>=w.spatial.x||r.y>=w.spatial.y||
    r.phase>=w.temporal||r.carrier>=w.spectral)return {};
 return M::BiDiBonding_YAN({w.spatial.channels,w.temporal,w.spectral},
  {r.y*w.spatial.x+r.x,r.phase,r.carrier,true});
}
constexpr bool ADMITTED(PYRAMID p,ROUTE r) noexcept {
 auto a=YAN(p,r);auto w=COREAO(p);
 return a.valid&&w.valid&&a.id<w.supported_channels;
}
constexpr ROUTE NAVIGATE(PYRAMID p,ROUTE r,DIRECTION d) noexcept {
 auto w=COREAO(p);
 if(!YAN(p,r).valid)return {};
 switch(d){
 case DIRECTION::NORTH:if(!r.y)return {};--r.y;break;
 case DIRECTION::SOUTH:if(r.y==w.spatial.y-1)return {};++r.y;break;
 case DIRECTION::WEST:if(!r.x)return {};--r.x;break;
 case DIRECTION::EAST:if(r.x==w.spatial.x-1)return {};++r.x;break;
 default:return {};
 }
 return r;
}
constexpr M::WINDOW VIEWPORT(PYRAMID p,ROUTE r) noexcept {
 auto w=COREAO(p);
 if(!YAN(p,r).valid)return {};
 return M::VIEWPORT(p.carrier,p.source,r.y*w.spatial.x+r.x);
}
// Physical grid count must match the declared independent carriers.
// This does not verify provisioned hardware or link capacity.
constexpr O::CHANNEL SPECTRAL(PYRAMID p,ROUTE r,O::GRID g) noexcept {
 if(!YAN(p,r).valid||g.count!=p.physical_carriers)return {};
 return O::YAN(g,r.carrier);
}
struct B_CHANNEL {
 U source_id,witness_id;
 ROUTE route;
 unsigned alpha,magenta;
};
constexpr bool B_VALID(PYRAMID p,B_CHANNEL b) noexcept {
 return b.source_id&&b.witness_id&&b.alpha<=255&&b.magenta<=255&&
        ADMITTED(p,b.route);
}
constexpr NEVERNOTDIE::FRACTION PRESENT(PYRAMID p,B_CHANNEL b,
 unsigned background,unsigned foreground) noexcept {
 if(!B_VALID(p,b))return {};
 return NEVERNOTDIE::ALPHA(background,foreground,b.alpha);
}
// No scripts, actual codec execution, optical provisioning or hidden-reel claim.
// Bandwidth is a uniform per-reel estimate, excludes overhead.
// Admission is deterministic prefix allocation, not a fairness policy.
inline constexpr PYRAMID SINGLE{{5120,2880},{1280,720},240,30,1,384000000,3000000};
inline constexpr PYRAMID CWDM{{5120,2880},{1280,720},240,30,18,6912000000ULL,3000000};
inline constexpr PYRAMID DWDM{{5120,2880},{1280,720},240,30,80,30720000000ULL,3000000};
inline constexpr PYRAMID EXAMPLE96{{5120,2880},{1280,720},240,30,96,1000000000,3000000};
static_assert(COREAO(SINGLE).geometric_channels==128);
static_assert(COREAO(SINGLE).spatial.airgap==0);
static_assert(COREAO(CWDM).geometric_channels==2304);
static_assert(COREAO(DWDM).geometric_channels==10240);
static_assert(COREAO(EXAMPLE96).geometric_channels==12288);
static_assert(COREAO(EXAMPLE96).supported_channels==333);
static_assert(COREAO(EXAMPLE96).bandwidth_airgap==1000000);
constexpr bool fixtures() noexcept {
 for(U i=0;i<128;++i){
  auto r=YIN(SINGLE,i);auto a=YAN(SINGLE,r);
  if(!a.valid||a.id!=i||!ADMITTED(SINGLE,r))return false;
 }
 auto r=YIN(EXAMPLE96,12287);
 auto a=YAN(EXAMPLE96,r);
 if(!a.valid||a.id!=12287||r.x!=3||r.y!=3||r.phase!=7||r.carrier!=95)return false;
 if(ADMITTED(EXAMPLE96,r)||YIN(EXAMPLE96,12288).valid)return false;
 if(!ADMITTED(EXAMPLE96,YIN(EXAMPLE96,332))||ADMITTED(EXAMPLE96,YIN(EXAMPLE96,333)))return false;
 auto q=YIN(SINGLE,0);
 if(NAVIGATE(SINGLE,q,DIRECTION::NORTH).valid)return false;
 auto e=NAVIGATE(SINGLE,q,DIRECTION::EAST);
 if(YAN(SINGLE,e).id!=1||YAN(SINGLE,NAVIGATE(SINGLE,e,DIRECTION::WEST)).id!=0)return false;
 auto v=VIEWPORT(EXAMPLE96,r);
 if(!v.valid||v.x!=3840||v.y!=2160)return false;
 if(!SPECTRAL(CWDM,YIN(CWDM,2303),O::CWDM).valid)return false;
 if(SPECTRAL(EXAMPLE96,r,O::DWDM).valid)return false;
 auto alpha=PRESENT(SINGLE,{1,2,q,0,255},120,255);
 if(!alpha.valid||alpha.numerator!=120ULL*255)return false;
 return !COREAO({{5120,2880},{1280,720},240,0,1,0,1}).valid
     && !COREAO({{5120,2880},{1280,720},240,30,M::MAX,0,1}).valid;
}
static_assert(fixtures());
}
