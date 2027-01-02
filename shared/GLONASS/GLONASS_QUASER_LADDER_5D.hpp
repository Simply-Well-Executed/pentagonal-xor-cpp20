// SPDX-License-Identifier: 0BSD
#pragma once
#include "../PHASINGSTAR.hpp"
#include "GLONASS_LINKING_TWIST.hpp"
#include "../RULER.hpp"
#include "../../include/BOOLEANSTAR_CALCI_THEORYMID.hpp"
namespace GLONASS::QUASER_LADDER {
namespace P=::swe::geometry::phasingstar;
namespace C=::BOOLEANSTAR::CALCI;
namespace T=C::THEORYMID;
namespace R=::SWE::physical_sciences::RULER;
namespace L=::GLONASS::LINKING_TWIST;
using U=R::U;using I=C::I;
inline constexpr unsigned MAX_DIM=5;
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
struct QUASER {U id{};P::BIT bit{true,false};};
struct QBYTE {QUASER vertex[3]{};P::BIT linking{true,false};};
// Fourth independent bit is explicit, not derived from the other three.
// Three vertices alone carry 3 bits. The independent linking bit adds one.
constexpr bool valid(const QBYTE& q) noexcept {
 if(!q.linking.present)return false;
 for(unsigned i=0;i<3;++i){
  if(!q.vertex[i].id||!q.vertex[i].bit.present)return false;
  for(unsigned j=0;j<i;++j)if(q.vertex[i].id==q.vertex[j].id)return false;
 }
 return true;
}
constexpr unsigned pack(const QBYTE& q) noexcept {
 if(!valid(q))return 16;
 unsigned v=unsigned(q.linking.value)<<3;
 for(unsigned i=0;i<3;++i)v|=unsigned(q.vertex[i].bit.value)<<i;
 return v;
}
struct HEXA {QBYTE triangle[2]{};};
constexpr unsigned pack(const HEXA& h) noexcept {
 unsigned a=pack(h.triangle[0]),b=pack(h.triangle[1]);
 if(a>=16||b>=16)return 256;
 for(auto x:h.triangle[0].vertex)for(auto y:h.triangle[1].vertex)if(x.id==y.id)return 256;
 return (a<<4)|b;
}
constexpr QBYTE unpack(unsigned v,U first) noexcept {
 if(v>=16||!first||first>~U(0)-2)return {};
 QBYTE q{};for(unsigned i=0;i<3;++i)q.vertex[i]={first+i,{bool(v&(1u<<i)),true}};
 q.linking={bool(v&8),true};return q;
}
constexpr HEXA unpack_byte(unsigned v,U first) noexcept {
 if(v>=256||!first||first>~U(0)-5)return {};
 return {{unpack(v>>4,first),unpack(v&15,first+3)}};
}
// Geometry ladder: graph line, exact equilateral planar triangle, triangular
// prism, time extrusion, spectral-channel extrusion. Lattice metric is
// x^2+3*y^2+z^2; physical Cartesian x,y = x/2,sqrt(3)*y/2.
struct POINT {I axis[MAX_DIM]{};};
struct EDGE {unsigned a{},b{};};
struct MESH {unsigned dim{},vertices{},edges{};POINT point[24]{};EDGE edge[60]{};bool valid=false;};
constexpr MESH geometry(unsigned d) noexcept {
 MESH m{};if(d<1||d>MAX_DIM||!R::EQ::ordinary(d))return m;
 m.dim=d;
 if(d==1){m.vertices=2;m.edges=1;m.point[1].axis[0]=2;m.edge[0]={0,1};}
 else {
  m.vertices=3;m.edges=3;
  m.point[0].axis[0]=2;m.point[1].axis[0]=-1;m.point[1].axis[1]=1;
  m.point[2].axis[0]=-1;m.point[2].axis[1]=-1;
  // Equilateral: squared Cartesian side =3 (weighted lattice distance /4).
  m.edge[0]={0,1};m.edge[1]={1,2};m.edge[2]={2,0};
  for(unsigned k=3;k<=d;++k){
   unsigned v=m.vertices,e=m.edges;
   for(unsigned i=0;i<v;++i){m.point[v+i]=m.point[i];m.point[v+i].axis[k-1]=2;}
   for(unsigned i=0;i<e;++i)m.edge[e+i]={m.edge[i].a+v,m.edge[i].b+v};
   for(unsigned i=0;i<v;++i)m.edge[2*e+i]={i,v+i};
   m.vertices=2*v;m.edges=2*e+v;
  }
 }
 m.valid=true;return m;
}
constexpr C::Q spatial_distance2(POINT a,POINT b,unsigned d) noexcept {
 if(d<1||d>3)return C::bad();
 C::Q total=C::make(0,1);
 for(unsigned i=0;i<d;++i){
  auto x=C::make(a.axis[i],2),y=C::make(b.axis[i],2);
  auto delta=C::add(x,C::neg(y));
  auto sq=C::mul(delta,delta);
  if(i==1)sq=C::mul(sq,C::make(3,1));
  total=C::add(total,sq);
 }
 return total;
}
// CALCI 3D calculator handles rational lattice components; no approximation
// of sqrt(3), and its sign operations preserve the weighted metric.
constexpr bool calculate3(POINT p,T::Route route,POINT& out) noexcept {
 T::Point source{C::make(p.axis[0],1),C::make(p.axis[1],1),C::make(p.axis[2],1)},q{},back{};
 if(!T::tx_route(source,route,q)||!T::rx_route(q,route,back)||!T::equal(source,back)||
 q.x.d!=1||q.y.d!=1||q.z.d!=1)return false;
 auto r=p;r.axis[0]=q.x.n;r.axis[1]=q.y.n;r.axis[2]=q.z.n;out=r;return true;
}
// Separate RULER records: spatial lattice coefficient, logical time,
// spectral channel index. Mixed-unit components are never summed as distance.
constexpr R::VALUE measure(I value,unsigned axis,U source,U protocol) noexcept {
 if(axis>=MAX_DIM)return {};
 R::DIMENSION dimension{};
 if(axis<3)dimension.exponent[0]=1;
 if(axis==3)dimension.exponent[2]=1;
 return {REDUX::fraction(C::mag(value),2,value<0),axis<4?R::UNIT::CUSTOM:R::UNIT::COUNT,
 dimension,R::KIND::CALCULATED,source,protocol,0,0};
}
struct RECORD {MESH mesh{};R::VALUE coordinate[24][MAX_DIM]{};U source{},protocol{};STATUS state=STATUS::HOLD;};
constexpr STATUS build(unsigned d,U source,U protocol,RECORD& out) noexcept {
 if(!source||!protocol)return STATUS::INVALID;
 RECORD r{};r.mesh=geometry(d);if(!r.mesh.valid)return STATUS::INVALID;
 r.source=source;r.protocol=protocol;
 for(unsigned i=0;i<r.mesh.vertices;++i)for(unsigned j=0;j<d;++j){
  r.coordinate[i][j]=measure(r.mesh.point[i].axis[j],j,source,protocol);
  if(!R::VALID(r.coordinate[i][j]))return STATUS::HOLD;
 }
 r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 for(unsigned v=0;v<256;++v)if(pack(unpack_byte(v,1))!=v)return false;
 constexpr unsigned nv[]{2,3,6,12,24},ne[]{1,3,9,24,60};
 for(unsigned d=1;d<=5;++d){
  RECORD r{};if(build(d,1,1,r)!=STATUS::EXACT||r.mesh.vertices!=nv[d-1]||r.mesh.edges!=ne[d-1])return false;
  for(unsigned i=0;i<r.mesh.edges;++i)if(r.mesh.edge[i].a>=r.mesh.vertices||r.mesh.edge[i].b>=r.mesh.vertices)return false;
 }
 auto m=geometry(2);
 for(unsigned i=0;i<3;++i)if(!C::equal(spatial_distance2(m.point[i],m.point[(i+1)%3],2),C::make(3,1)))return false;
 POINT p{{2,1,2,4,6}},q{},back{};T::Route route{};
 if(!T::push(route,T::Op::dutch)||!calculate3(p,route,q)||!calculate3(q,route,back))return false;
 for(unsigned i=0;i<5;++i)if(p.axis[i]!=back.axis[i])return false;
 return !geometry(0).valid&&!geometry(6).valid&&L::SYMBOL==U'\u0142';
}
static_assert(fixtures());
}
