/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_AREA_R28.hpp"
#include "ARRI_DEDUPLEX_SNR_R23.hpp"
// R29 active successor. No SHADOW, MITOSIS or HEDGEHOG input/dependency.
namespace SWE::ARRI_TPS_R29 {
namespace A=ARRI_AREA_R28;namespace D=ARRI_DEDUPLEX_SNR_R23;namespace B=D::B;
using I=D::I;using U=D::U;using Result=D::Result;
enum class Family:unsigned {A,B,C};
struct Domain {Family family{};unsigned numeral{};I twice_value{};bool projection{};};
struct AxisCheck {A::Report area{};I square_witness{},square_reference{};};
struct Checks {AxisCheck axis[3]{};Domain domain[12]{};};
struct Coordinate {I x{},y{},z{};};
struct Third {U source{};unsigned id{};I z{};};
struct Request {A::Request family[3]{};Third third[63]{};unsigned count{};};
struct Node {U source{};unsigned id{},parent=B::none;Coordinate point{};};
struct Active {
 B::Map map{};D::Snapshot observation{};Request request{};Checks checks{};
 D::Report compact{};Node node[63]{};unsigned count{},edges{};
};
constexpr Result checks(const Request& in,Checks& out) noexcept {
 Checks r{};
 for(unsigned j=0;j<3;++j){
  auto& w=r.axis[j];const auto s=A::qalci(in.family[j],w.area);
  if(s==A::Status::REJECTED)return Result::REJECTED;
  if(s!=A::Status::PASS)return Result::HOLD;
  const I t=4*w.area.root-1;
  w.square_witness=t*t;w.square_reference=w.area.discriminant;
  if(w.square_witness!=w.square_reference)return Result::HOLD;
  for(unsigned k=0;k<4;++k)
   r.domain[4*j+k]={static_cast<Family>(j),k+1,w.area.domain[k].twice_area,k==2};
 }
 out=r;return Result::PASS;
}
// R24 full-depth XY lattice reproduced independently. The third real
// coordinate is caller supplied, not inferred from a projection or weight.
constexpr bool xy(unsigned depth,unsigned address,Coordinate& out) noexcept {
 if(depth>5)return false;
 const unsigned w=1u<<depth;if(address>=w)return false;
 out.x=(2*static_cast<I>(address)+1-static_cast<I>(w))*768/static_cast<I>(w);
 out.y=-512+static_cast<I>(depth)*1024/5;return true;
}
constexpr bool plane(I x,I y,I a3) noexcept {
 if(x<-1004||x>1004||y<-1004||y>1004||a3<=0||a3>4096)return false;
 const I v=x*x+y*y;
 return v<=1004LL*1004LL&&2*v<=a3*1024LL*1024LL;
}
constexpr bool admitted(Coordinate p,const Checks& a) noexcept {
 return plane(p.x,p.y,a.axis[0].area.domain[2].twice_area)&&
 plane(p.y,p.z,a.axis[1].area.domain[2].twice_area)&&
 plane(p.z,p.x,a.axis[2].area.domain[2].twice_area);
}
// Independent construction: no donor coordinate or receipt consumed.
constexpr Result build(const B::Map& m,const D::Snapshot& s,const Request& in,Active& out) noexcept {
 if(!B::valid(m)||in.count>63)return Result::REJECTED;
 if(m.count!=64||in.count!=63)return Result::HOLD;
 Active r{};const auto ck=checks(in,r.checks);if(ck!=Result::PASS)return ck;
 const auto st=D::project(m,s,2,r.compact);if(st!=Result::PASS)return st;
 bool seen[64]{};I z[64]{};
 for(unsigned i=0;i<in.count;++i){
  const auto& t=in.third[i];
  if(!t.id||t.id>=64||seen[t.id]||t.source!=m.record[0].source||t.z<-1004||t.z>1004)return Result::REJECTED;
  seen[t.id]=true;z[t.id]=t.z;
 }
 for(unsigned i=1;i<64;++i){
  if(!seen[i])return Result::HOLD;
  const auto& b=m.record[i];Coordinate p{};
  if(!xy(b.depth,b.address,p))return Result::HOLD;
  p.z=z[i];if(!admitted(p,r.checks))return Result::HOLD;
  r.node[r.count++]={m.record[0].source,i,b.parent,p};
 }
 if(r.compact.identities!=63||r.compact.visible+r.compact.hidden!=63)return Result::HOLD;
 r.map=m;r.observation=s;r.request=in;r.edges=62;out=r;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
