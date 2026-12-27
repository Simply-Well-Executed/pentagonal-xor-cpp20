/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_DUPLOT_MEOSIS_ZCLINE_R24.hpp"
#include "eulers_jig_canonical.hpp"
// Offline measurement representations and ordered display projection.
namespace SWE::ARRI_E_JIG_SNR_SEQUENCE_R25 {
namespace Z=ARRI_DUPLOT_MEOSIS_ZCLINE_R24;
namespace D=Z::D;namespace B=Z::B;
using I=D::I;using U=D::U;using Result=D::Result;
enum class Jig:unsigned {FAST,SLOW,STANDARD};
struct Profile {Jig kind{};unsigned a{},b{},c{};};
inline constexpr Profile profiles[3]={{Jig::FAST,40,32,7},{Jig::SLOW,40,32,14},{Jig::STANDARD,24,32,40}};
inline constexpr U canonical_area_x1e17=swe::eulers_jig::ONE_TRIANGLE_X1E17;
enum class Unit:unsigned {DB,DBM,DBW};
struct Cell {Jig jig{};Unit unit{};I common_shift_mdb{},signal{},noise{},snr_mdb{};};
struct Qualification {bool unit_consistent{},jig_calibrated{};};
// ABCDEQ is local to this worksheet. B is noise-referenced dB,
// C is absolute dBm, D is absolute dBW; each contains three E rows.
// A retains the original sample, Q separates consistency/calibration.
using OriginalSample=D::Sample;
struct Log {
 OriginalSample A{};Cell B[3]{},C[3]{},D[3]{};Profile E[3]{};
 Qualification Q{};I snr_mdb{};
};
constexpr Cell cell(Jig j,Unit u,I s,I n,I g) noexcept {
 return {j,u,g,s+g,n+g,(s+g)-(n+g)};
}
// Row digits are used ONLY as illustrative common-mode test offsets
// in milli-dB. No definition of a physical JIG weighting is inferred.
constexpr Result logs(const D::Sample& in,Log& out) noexcept {
 if(!in.power_known)return Result::HOLD;
 if(!D::power(in.signal_mdbm)||!D::power(in.noise_mdbm))return Result::REJECTED;
 Log z{};z.A=in;
 const I s=in.signal_mdbm,n=in.noise_mdbm;
 z.snr_mdb=s-n;
 for(unsigned i=0;i<3;++i){
  const auto p=profiles[i];z.E[i]=p;
  z.B[i]=cell(p.kind,Unit::DB,z.snr_mdb,0,static_cast<I>(p.a));
  z.C[i]=cell(p.kind,Unit::DBM,s,n,static_cast<I>(p.b));
  z.D[i]=cell(p.kind,Unit::DBW,s-30000,n-30000,static_cast<I>(p.c));
  if(z.B[i].snr_mdb!=z.snr_mdb||z.C[i].snr_mdb!=z.snr_mdb||
   z.D[i].snr_mdb!=z.snr_mdb)return Result::HOLD;
 }
 z.Q.unit_consistent=true; // not an independently calibrated SNR
 out=z;return Result::PASS;
}
enum class Stage:unsigned {EXPANDED,DUPLOT,DEDUPLEX,COMPACT};
struct Full {unsigned count{};Z::Mark mark[63]{};};
struct Report {
 Stage order[4]{};
 Full expanded{},mirror{};
 Z::Report deduplex{},compact{};
 bool log_known[64]{};Log log[64]{};
};
constexpr void merge(D::Summary& a,const D::Summary& b) noexcept {
 if(b.rankable){
  if(!a.rankable||b.min_snr_mdb<a.min_snr_mdb)a.min_snr_mdb=b.min_snr_mdb;
  if(!a.rankable||b.max_snr_mdb>a.max_snr_mdb)a.max_snr_mdb=b.max_snr_mdb;
 }
 a.identities+=b.identities;a.inside+=b.inside;a.outside+=b.outside;
 a.unknown+=b.unknown;a.rankable+=b.rankable;a.leaves+=b.leaves;
}
constexpr bool same(const D::Summary& a,const D::Summary& b) noexcept {
 return a.identities==b.identities&&a.inside==b.inside&&a.outside==b.outside&&
 a.unknown==b.unknown&&a.rankable==b.rankable&&a.leaves==b.leaves&&
 a.min_snr_mdb==b.min_snr_mdb&&a.max_snr_mdb==b.max_snr_mdb;
}
constexpr unsigned ancestor(const B::Map& m,unsigned i) noexcept {
 while(m.record[i].depth>2)i=m.record[i].parent;
 return i;
}
// COMPACT is derived from DEDUPLEX buckets, not a fresh primary view.
// Internal stage: called only after successful R24 projection.
namespace detail {
constexpr Result compact(const B::Map& m,const Z::Report& from,Z::Report& out) noexcept {
 if(!B::valid(m)||from.projection.identities!=m.count-1||
 from.projection.depth!=3||from.projection.ranked>63||from.count>63)
  return Result::REJECTED;
 Z::Report z{};z.projection=from.projection;
 auto& p=z.projection;p.depth=2;p.visible=p.hidden=0;
 for(unsigned i=0;i<64;++i)p.stub[i]={};
 for(unsigned i=1;i<m.count;++i){
  const unsigned owner=from.projection.node[i].owner;
  if(!owner||owner>=m.count)return Result::HOLD;
  const unsigned dest=ancestor(m,owner);
  p.node[i].owner=dest;
  if(i==owner)merge(p.stub[dest],from.projection.stub[i]);
 }
 bool emitted[64]{};unsigned covered=0;
 for(unsigned i=1;i<m.count;++i){
  if(p.node[i].owner!=i){++p.hidden;continue;}
  ++p.visible;covered+=p.stub[i].identities;
  const auto& r=m.record[i];
  if(i!=1&&(r.parent>=i||!emitted[r.parent]))return Result::HOLD;
  Z::Mark mark{i,r.parent,{}};
  if(!Z::zcline(r.depth,r.address,2,mark.point))return Result::HOLD;
  emitted[i]=true;z.mark[z.count++]=mark;
 }
 if(covered!=p.identities||z.count!=p.visible||p.visible+p.hidden!=p.identities)return Result::HOLD;
 // Countercheck only, after compact stage; no substitution of output.
 D::Report check{};
 if(D::project(m,p.source,2,check)!=Result::PASS||check.visible!=p.visible||
 check.hidden!=p.hidden||check.ranked!=p.ranked)return Result::HOLD;
 for(unsigned i=1;i<m.count;++i)
  if(check.node[i].owner!=p.node[i].owner||!same(check.stub[i],p.stub[i]))return Result::HOLD;
 for(unsigned i=0;i<p.ranked;++i)if(check.rank[i]!=p.rank[i])return Result::HOLD;
 out=z;return Result::PASS;
}
} // namespace detail
constexpr Result run(const B::Map& m,const D::Snapshot& s,Report& out) noexcept {
 if(!B::valid(m))return Result::REJECTED;
 Report z{};
 z.order[0]=Stage::EXPANDED;
 // Full structural view includes every node even when all evidence is outside.
 for(unsigned i=1;i<m.count;++i){
  const auto& r=m.record[i];Z::Mark a{i,r.parent,{}};
  if(!Z::zcline(r.depth,r.address,B::max_depth,a.point))return Result::HOLD;
  z.expanded.mark[z.expanded.count++]=a;
 }
 z.order[1]=Stage::DUPLOT;
 for(unsigned i=0;i<z.expanded.count;++i){
  const auto& a=z.expanded.mark[i];auto b=a;Z::Mark bond{};
  if(!Z::duplot(a.point,b.point)||!Z::meosis(a,b,bond))return Result::HOLD;
  z.mirror.mark[z.mirror.count++]=b;
 }
 z.order[2]=Stage::DEDUPLEX;
 const auto st=Z::project(m,s,3,z.deduplex);
 if(st!=Result::PASS)return st;
 for(unsigned i=1;i<m.count;++i){
  const auto& n=z.deduplex.projection.node[i];
  if(!n.snr_known)continue;
  if(n.sample_index>=s.count||logs(s.sample[n.sample_index],z.log[i])!=Result::PASS||
   z.log[i].snr_mdb!=n.snr_mdb)return Result::HOLD;
  z.log_known[i]=true;
 }
 z.order[3]=Stage::COMPACT;
 const auto c=detail::compact(m,z.deduplex,z.compact);
 if(c!=Result::PASS)return c;
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
