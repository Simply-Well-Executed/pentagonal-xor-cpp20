// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMINSTAR.hpp"
#include "ILI_JOINER.hpp"
#include "THAIZARKEEPERS.hpp"
namespace GLONASS::ALLISEE {
namespace S=::GLONASS::SUMINSTAR;
namespace J=::GLONASS::ILI_JOINER;
namespace T=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
namespace B=::swe::geometry::booleanstar;
using U=S::U;
inline constexpr U PROTOCOL=0x414c4c4953454501ULL;
enum class FACE:unsigned { QUIS,NEXUS,VERITAS,TEMPUS,LOCUS,CLOCK };
enum class FORM:unsigned { RELINK=3,SHORTCUT=4,BLOB_TYPER=5,FEARYAMID=6 };
enum class STATUS { HOLD,READY,INVALID,CONTRADICTED };
struct PANEL {U lane[3]{};unsigned count{};};
// Each database axis occurs once; clock is an independent presentation witness.
// Axis 3 is an observation tick, not femtoseconds or a historical year.
inline constexpr unsigned AXIS[5][3]={{0,5,0},{1,0,0},{2,6,7},{3,8,9},{4,10,0}};
inline constexpr unsigned COUNT[5]={2,1,3,3,2};
struct FRAME {
 U protocol{},snapshot{},revision{},clock_source{};
 PANEL face[6]{};S::ROW source{};T::CLOCK clock{};bool ready=false;
};
constexpr bool present(const S::ROW& row,U snapshot,U revision,T::CLOCK clock,U clock_source,FRAME& out) noexcept {
 if(!S::valid(row)||!snapshot||!revision||!clock_source||!T::VALID(clock))return false;
 FRAME f{};f.protocol=PROTOCOL;f.snapshot=snapshot;f.revision=revision;f.clock_source=clock_source;
 f.source=row;f.clock=clock;
 for(unsigned p=0;p<5;++p){f.face[p].count=COUNT[p];
  for(unsigned i=0;i<COUNT[p];++i)f.face[p].lane[i]=S::axis(row,AXIS[p][i]);}
 f.face[5]={{clock.seconds,clock.femtoseconds,clock_source},3};
 f.ready=true;out=f;return true;
}
constexpr bool verify(const FRAME& f,const S::ROW& row,U snapshot,U revision,T::CLOCK clock,U source) noexcept {
 if(!f.ready||!S::valid(f.source)||!S::valid(row)||!S::equal(f.source,row))return false;
 FRAME expected{};if(!present(row,snapshot,revision,clock,source,expected))return false;
 if(f.protocol!=expected.protocol||f.snapshot!=snapshot||f.revision!=revision||f.clock_source!=source||
 f.clock.seconds!=clock.seconds||f.clock.femtoseconds!=clock.femtoseconds)return false;
 for(unsigned p=0;p<6;++p){if(f.face[p].count!=expected.face[p].count)return false;
  for(unsigned i=0;i<3;++i)if(f.face[p].lane[i]!=expected.face[p].lane[i])return false;}
 return true;
}
// RELINK is an explicit typed event, never a claim inferred from display proximity.
constexpr bool relink(const J::EVENT& e,J::KEY a,J::KEY b) noexcept {return J::relates(e,a,b);}
// SHORTCUT is a scoped reference, not the value. No lifetime extension implied.
struct SHORTCUT {U snapshot{},revision{},locator{},object{},generation{};};
constexpr bool valid(SHORTCUT x) noexcept{return x.snapshot&&x.revision&&x.locator&&x.object&&x.generation;}
constexpr bool same(SHORTCUT a,SHORTCUT b) noexcept {
 return valid(a)&&valid(b)&&a.snapshot==b.snapshot&&a.revision==b.revision&&a.locator==b.locator&&a.object==b.object&&a.generation==b.generation;
}
enum class VALUE { MISSING,SQL_NULL,PRESENT };
struct BLOB_TYPER {U object{},type{},source{},revision{},transaction{},maximum{},length{};VALUE value=VALUE::MISSING;};
constexpr bool valid(const BLOB_TYPER& t) noexcept {
 return t.object&&t.type&&t.source&&t.revision&&t.transaction&&t.length<=t.maximum&&
 (t.value==VALUE::PRESENT||(t.length==0&&(t.value==VALUE::MISSING||t.value==VALUE::SQL_NULL)));
}
struct BLOB_VIEW {BLOB_TYPER type{};const unsigned char* bytes{};};
constexpr bool valid(const BLOB_VIEW& v) noexcept {
 return valid(v.type)&&(v.type.value==VALUE::PRESENT?(!v.type.length||v.bytes!=nullptr):v.bytes==nullptr);
}
// All five P and both Q witnesses required. Missing evidence cannot pass.
// The Boolean result does not allocate bytes or certify caller provenance.
constexpr STATUS admit(const BLOB_VIEW& v,const S::I::WITNESS (&w)[7]) noexcept {
 if(!valid(v))return STATUS::INVALID;
 if(v.type.value!=VALUE::PRESENT)return STATUS::HOLD;
 B::STEP steps[7]{};for(unsigned i=0;i<7;++i)steps[i]={B::OP::AND,w[i].value,w[i].present};
 const auto r=B::chain(true,steps,7);
 if(r.result.status!=B::STATUS::READY)return STATUS::HOLD;
 return r.result.value?STATUS::READY:STATUS::CONTRADICTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
