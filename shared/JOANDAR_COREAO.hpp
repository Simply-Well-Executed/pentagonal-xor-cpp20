// SPDX-License-Identifier: 0BSD
#pragma once
#include "northsouthwesteast.hpp"
// JOANDAR is an isolated review snapshot and must not be included alongside
// its original headers. This fold operates on coordinates, not source bodies.
namespace JOANDAR_COREAO {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
struct TOPOLOGY {U extent[9];};
struct COORDINATE {U axis[9];bool valid;};
struct FOLD {U index,extent;bool valid;};
struct TRACE {FOLD stage[9];bool valid;};
// Axis 0 is least significant. Preserve all nine extents for inversion.
// No assertion of physical equivalence between dimensions.
constexpr TRACE YIN(TOPOLOGY t,COORDINATE c) noexcept {
 TRACE out{};
 if(!c.valid)return out;
 U index=0,extent=1;
 for(unsigned i=0;i<9;++i){
  U e=t.extent[i],x=c.axis[i];
  if(!e||x>=e||extent>MAX/e)return {};
  index+=x*extent;extent*=e;
  out.stage[i]={index,extent,true};
 }
 out.valid=true;return out;
}
constexpr COORDINATE YAN(TOPOLOGY t,U index) noexcept {
 COORDINATE c{};U extent=1;
 for(unsigned i=0;i<9;++i){
  U e=t.extent[i];
  if(!e||extent>MAX/e)return {};
  extent*=e;
 }
 if(index>=extent)return {};
 for(unsigned i=0;i<9;++i){
  c.axis[i]=index%t.extent[i];index/=t.extent[i];
 }
 c.valid=true;return c;
}
constexpr bool SAME(COORDINATE a,COORDINATE b) noexcept {
 if(!a.valid||!b.valid)return false;
 for(unsigned i=0;i<9;++i)if(a.axis[i]!=b.axis[i])return false;
 return true;
}
// Example axes: spatial X, spatial Y, temporal phase, carrier,
// layer, alpha, magenta, route direction, revision slot.
// The last five axes are illustrative addressing fields, not extra capacity.
inline constexpr TOPOLOGY BINARY{{2,2,2,2,2,2,2,2,2}};
constexpr bool fixtures() noexcept {
 for(U i=0;i<512;++i){
  auto c=YAN(BINARY,i);auto f=YIN(BINARY,c);
  if(!f.valid||f.stage[8].index!=i||f.stage[8].extent!=512||
     !SAME(c,YAN(BINARY,f.stage[8].index)))return false;
  for(unsigned j=0;j<9;++j)
   if(f.stage[j].extent!=(1ULL<<(j+1)))return false;
 }
 if(YAN(BINARY,512).valid)return false;
 constexpr TOPOLOGY overflow{{MAX,2,1,1,1,1,1,1,1}};
 constexpr COORDINATE zero{{0,0,0,0,0,0,0,0,0},true};
 return !YIN(overflow,zero).valid&&!YAN(overflow,0).valid;
}
static_assert(fixtures());
}
