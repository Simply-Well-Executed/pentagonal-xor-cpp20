// SPDX-License-Identifier: 0BSD
#pragma once
namespace REELNATIVE_MULTIPLEX {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
struct RASTER {unsigned w,h;};
struct PACK {U x,y,channels,carrier,payload,airgap;bool valid;};
constexpr PACK SNOWCRASH(RASTER c,RASTER s) noexcept {
 if(!c.w||!c.h||!s.w||!s.h)return {};
 U x=c.w/s.w,y=c.h/s.h;
 if(!x||!y)return {};
 U n=x*y,area=U(c.w)*c.h,p=n*U(s.w)*s.h;
 return {x,y,n,area,p,area-p,true};
}
struct POINT {U x,y;bool valid;};
struct PHASE {U channel,x,y;bool valid;};
template<unsigned BX,unsigned BY> struct NATIVEPIXEL {
 static_assert(BX<=4&&BY<=4);
 static constexpr U X=1ULL<<BX,Y=1ULL<<BY,N=X*Y;
 static constexpr PHASE YIN(POINT p) noexcept {
  if(!p.valid)return {};
  return {p.x%X+X*(p.y%Y),p.x/X,p.y/Y,true};
 }
 static constexpr POINT YAN(PHASE p) noexcept {
  if(!p.valid||p.channel>=N)return {};
  U a=p.channel%X,b=p.channel/X;
  if(p.x>(MAX-a)/X||p.y>(MAX-b)/Y)return {};
  return {p.x*X+a,p.y*Y+b,true};
 }
};
using NIBBLE=NATIVEPIXEL<2,2>;
struct WINDOW {U x,y,w,h;bool valid;};
constexpr WINDOW VIEWPORT(RASTER c,RASTER s,U channel) noexcept {
 auto p=SNOWCRASH(c,s);
 if(!p.valid||channel>=p.channels)return {};
 return {(channel%p.x)*s.w,(channel/p.x)*s.h,s.w,s.h,true};
}
struct PYRAMID {U spatial,temporal,spectral;};
struct CAPACITY {PYRAMID source;U channels;bool valid;};
constexpr CAPACITY PERPLEX(PYRAMID p) noexcept {
 if(!p.spatial||!p.temporal||!p.spectral||p.spatial>MAX/p.temporal)
  return {p,0,false};
 U st=p.spatial*p.temporal;
 if(st>MAX/p.spectral)return {p,0,false};
 return {p,st*p.spectral,true};
}
struct ROUTE {U spatial,temporal,spectral;bool valid;};
constexpr ROUTE BiDiBonding_YIN(PYRAMID p,U id) noexcept {
 auto c=PERPLEX(p);if(!c.valid||id>=c.channels)return {};
 U a=id%p.spatial;id/=p.spatial;
 return {a,id%p.temporal,id/p.temporal,true};
}
struct ADDRESS {U id;bool valid;};
constexpr ADDRESS BiDiBonding_YAN(PYRAMID p,ROUTE r) noexcept {
 auto c=PERPLEX(p);
 if(!c.valid||!r.valid||r.spatial>=p.spatial||r.temporal>=p.temporal||r.spectral>=p.spectral)return {};
 return {(r.spectral*p.temporal+r.temporal)*p.spatial+r.spatial,true};
}
// Declarative B-channel metadata, not executable scripts or MPEG B pictures.
struct B_CHANNEL {U source_id;RASTER native;ROUTE route;U witness_id;};
constexpr bool B_VALID(B_CHANNEL b,PYRAMID p) noexcept {
 return b.source_id&&b.native.w&&b.native.h&&b.witness_id&&BiDiBonding_YAN(p,b.route).valid;
}
template<unsigned D> struct MACROMICRO {
 static_assert(D>=1&&D<=10);
 template<class DATUM,class OP> static constexpr auto EXECUTE(const DATUM& d,const OP& op) noexcept(noexcept(op(d,D))) {return op(d,D);}
};
constexpr bool fixtures() noexcept {
 auto p=SNOWCRASH({5120,2880},{1280,720});
 if(!p.valid||p.channels!=16||p.airgap)return false;
 if(SNOWCRASH({8192,4320},{320,200}).channels!=525)return false;
 auto w=VIEWPORT({5120,2880},{1280,720},15);
 if(!w.valid||w.x!=3840||w.y!=2160)return false;
 if(VIEWPORT({5120,2880},{1280,720},16).valid)return false;
 auto e=NIBBLE::YIN({1919,1079,true});auto r=NIBBLE::YAN(e);
 if(e.channel!=15||!r.valid||r.x!=1919||r.y!=1079)return false;
 if(NIBBLE::YAN({16,0,0,true}).valid||NIBBLE::YAN({0,MAX,0,true}).valid)return false;
 constexpr PYRAMID q{16,8,96};
 if(PERPLEX(q).channels!=12288||PERPLEX({MAX,2,1}).valid)return false;
 for(U i=0;i<12288;++i){auto a=BiDiBonding_YAN(q,BiDiBonding_YIN(q,i));if(!a.valid||a.id!=i)return false;}
 return !BiDiBonding_YIN(q,12288).valid;
}
static_assert(fixtures());
}
