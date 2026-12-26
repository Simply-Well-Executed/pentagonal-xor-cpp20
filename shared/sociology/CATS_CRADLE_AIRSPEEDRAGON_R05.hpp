// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_ROCKET_R04.hpp"
#include "../PRINTEXAS_HYPERNION.hpp"
namespace SWE::sociology::CRADLE_R05 {
namespace R=CRADLE_R04;
namespace C=R::C;
namespace H=C::H;
namespace N=::PRINTEXAS::HYPERNION;
using U=H::U;
inline constexpr char CURRENT_NAME[]="TINYSTAR";
inline constexpr char MIRROR_NAME[]="AIRSPEEDRAGON";
static_assert(N::STATIONS==5&&H::FACE==5);
// Historical function remains at R04; only the current designation changes.
constexpr bool tinystar(H::PAGE& out) noexcept {return R::starscream(out);}
// Proposed reflection: reverse station display order, never rewrite identity,
// source, revision, witness state, generation or canonical station ordering.
struct Mirror final {U generation{};N::STATION face[5]{};};
constexpr unsigned reflection(unsigned i) noexcept {return i<5?4-i:5;}
constexpr bool valid_witness(N::WITNESS w) noexcept {
 return static_cast<unsigned>(w.state)<=static_cast<unsigned>(N::STATE::FAIL);
}
constexpr bool valid_station(const N::STATION& s,unsigned id) noexcept {
 return s.id==id&&valid_witness(s.p)&&valid_witness(s.q)&&valid_witness(s.pq)&&
 valid_witness(s.qq)&&valid_witness(s.pp)&&valid_witness(s.qqpps);
}
constexpr bool airspeeddragon(const N::MODEL& m,Mirror& out) noexcept {
 if(!m.generation)return false;
 Mirror v{};v.generation=m.generation;
 for(unsigned i=0;i<5;++i){
  if(!valid_station(m.station[i],i+1))return false;
  v.face[reflection(i)]=m.station[i];
 }
 out=v;return true;
}
constexpr bool recover(const Mirror& v,N::MODEL& out) noexcept {
 if(!v.generation)return false;
 N::MODEL m{};m.generation=v.generation;
 for(unsigned i=0;i<5;++i){
  if(!valid_station(v.face[i],5-i))return false;
  m.station[reflection(i)]=v.face[i];
 }
 out=m;return true;
}
constexpr bool same_witness(N::WITNESS a,N::WITNESS b) noexcept {
 return a.source==b.source&&a.revision==b.revision&&a.state==b.state;
}
constexpr bool same_station(const N::STATION& a,const N::STATION& b) noexcept {
 return a.id==b.id&&same_witness(a.p,b.p)&&same_witness(a.q,b.q)&&
 same_witness(a.pq,b.pq)&&same_witness(a.qq,b.qq)&&same_witness(a.pp,b.pp)&&
 same_witness(a.qqpps,b.qqpps);
}
constexpr bool same_model(const N::MODEL& a,const N::MODEL& b) noexcept {
 if(a.generation!=b.generation)return false;
 for(unsigned i=0;i<5;++i)if(!same_station(a.station[i],b.station[i]))return false;
 return true;
}
// Five changed TINYSTAR page words; separate from HYPERNION review stations.
// Values are biased R02 words, not physical speed. This is a derived view only.
inline constexpr unsigned positions[5]={14,15,16,22,23};
struct PageFace final {unsigned word{};U value{};};
struct PageMirror final {PageFace face[5]{};};
constexpr bool page_mirror(const H::PAGE& p,PageMirror& out) noexcept {
 C::State s{};if(!C::unpack(p,s))return false;
 PageMirror v{};
 for(unsigned i=0;i<5;++i)v.face[reflection(i)]={positions[i],p.word[positions[i]]};
 out=v;return true;
}
constexpr bool verify_page_mirror(const H::PAGE& p,const PageMirror& v) noexcept {
 PageMirror expected{};if(!page_mirror(p,expected))return false;
 for(unsigned i=0;i<5;++i)
  if(v.face[i].word!=expected.face[i].word||v.face[i].value!=expected.face[i].value)return false;
 return true;
}
// No actual reviewer PASS synthesized. UNKNOWN and FAIL survive the projection.
constexpr bool regression() noexcept {
 N::MODEL a{},b{};a.generation=1;
 for(unsigned i=0;i<5;++i)a.station[i].id=i+1;
 a.station[1].q={12,7,N::STATE::FAIL};
 Mirror v{};if(!airspeeddragon(a,v)||v.face[0].id!=5||v.face[4].id!=1||
 !recover(v,b)||!same_model(a,b)||N::ready(b))return false;
 v.face[0].id=1;
 return !recover(v,b)&&same_model(a,b);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
