/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// R32 common profile selection and bounded laboratory parameter planning.
// Immutable legacy algorithms do not acquire new physical semantics.
namespace GLONASS::BIOFIZZ::PROFILE_R32 {
using I=long long;using U=unsigned long long;
enum class Status:unsigned {PASS,HOLD,REJECTED};
enum class Feature:unsigned {
 ALONZ_ROOM,
 ARRI_AREA_R28,
 ARRI_BIRD_CHILD_MAP_R18,
 ARRI_BIRD_ROOT_BRIDGE_R20,
 ARRI_BIRD_TWIN_WEIGHT_MAP_R19,
 ARRI_BLOCK_PUZZLE_ASSIST_R16,
 ARRI_BLOCK_PUZZLE_R15,
 ARRI_DEDUPLEX_SNR_R23,
 ARRI_DIRECTORY_R21,
 ARRI_DUPLOT_MEOSIS_ZCLINE_R24,
 ARRI_EVENT_HORIZON_R22,
 ARRI_E_JIG_SNR_SEQUENCE_R25,
 ARRI_HEDGEHOG_R28,
 ARRI_RATIONAL_D_R30,
 ARRI_REASONABLE_R31,
 ARRI_SHADOW_MITOSIS_R27,
 ARRI_SHADOW_R26,
 ARRI_SHARD_FRAGMENT_VOXEL_R21,
 ARRI_TPS_R29,
 ARRI_VOXUM_R17,
 BIOFIZZ_ARRI_XX_R28,
 BIOFIZZ_ARRI_XX_R29,
 BIOFIZZ_ARRI_XX_R31,
 BIOFIZZ_AXYZY_G_R01,
 BIOFIZZ_C7,
 BIOFIZZ_CROWN_C7_R01,
 BIOFIZZ_CROWN_R01,
 BIOFIZZ_CROWN_R02,
 BIOFIZZ_CROWN_R03,
 BIOFIZZ_DISTORTION_R01,
 BIOFIZZ_ENGINE2D3D_R01,
 BIOFIZZ_EXCHANGE_XX_R05,
 BIOFIZZ_FLEC_R01,
 BIOFIZZ_FLEC_R02,
 BIOFIZZ_FLEC_R03,
 BIOFIZZ_FLEC_R04,
 BIOFIZZ_FLEC_R05,
 BIOFIZZ_FLEC_R06_ACOUSTICS,
 BIOFIZZ_FLEC_R06_BOUNDARY,
 BIOFIZZ_FLEC_R06_EM,
 BIOFIZZ_FLEC_R06_HYDRO,
 BIOFIZZ_FLEC_R06_INTEGRATION,
 BIOFIZZ_FLEC_R06_MATH,
 BIOFIZZ_FLEC_R07_AUDIT,
 BIOFIZZ_FLEC_R07_MEMORY,
 BIOFIZZ_FLEC_R07_NATIVE,
 BIOFIZZ_FLEC_R07_ORACLE,
 BIOFIZZ_FLEC_R07_SCHEDULER,
 BIOFIZZ_FLEC_R08_AUDIT,
 BIOFIZZ_FLEC_R08_DISPATCH,
 BIOFIZZ_FLEC_R08_PHYSICS,
 BIOFIZZ_FLEC_R08_RESOURCE,
 BIOFIZZ_FLEC_R09_DISPATCH,
 BIOFIZZ_FLEC_R09_EQUSIQUE,
 BIOFIZZ_FLEC_R09_EQUSIQUE_V02,
 BIOFIZZ_FLEC_R09_JACKET_COREAO,
 BIOFIZZ_FLEC_R09_JACKET_HARMONY,
 BIOFIZZ_FLEC_R09_LISP_MATRIX,
 BIOFIZZ_FLEC_R09_MILDRID,
 BIOFIZZ_FLEC_R09_PAULASPASTAR,
 BIOFIZZ_FLEC_R09_QUBIC_TENURE_V02,
 BIOFIZZ_FLEC_R09_RHYME,
 BIOFIZZ_FLEC_R09_RHYME_BIOFIZZ,
 BIOFIZZ_FLEC_R09_SAVON,
 BIOFIZZ_FLEC_R09_SOUNDSTAR,
 BIOFIZZ_FLEC_R09_SVINGVINE_TEXT_DELAY,
 BIOFIZZ_FLEC_R09_TASTE,
 BIOFIZZ_FLOMOTION_XX_R01,
 BIOFIZZ_FLOMOTION_XX_R02,
 BIOFIZZ_INERTIA_XX_R06,
 BIOFIZZ_JOINT_R01,
 BIOFIZZ_KITCHEN_PHY_R01,
 BIOFIZZ_MOSFETTING_R01,
 BIOFIZZ_NEIGHBORHOOD_R10,
 BIOFIZZ_ORGANISMS_R01,
 BIOFIZZ_PRECISION_XX_R03,
 BIOFIZZ_PROGRESSIVE_XX_R04,
 BIOFIZZ_TERMINAL_XX_R07,
 BIOFIZZ_TERMINAL_XX_R08,
 BIOFIZZ_TINASTAR_R01,
 BIOFIZZ_TPS_ZED_R10,
 BIOFIZZ_TRANSPORT_RING_R10,
 BIOFIZZ_TRICENTENNIAL_FICTION,
 BIOFIZZ_VECTORLONGA_ARRI_XX_R12,
 BIOFIZZ_VECTORLONGA_XX_R11,
 BIOFIZZ_VECTOR_ACCELERATION_XX_R09,
 FLOMOTION_ACCELERATION_R09,
 FLOMOTION_EXCHANGE_R05,
 FLOMOTION_HYPERNOVA_R03,
 FLOMOTION_HYPERNOVA_R04,
 FLOMOTION_INERTIA_R06,
 FLOMOTION_PRECISION_R03,
 FLOMOTION_PROGRESSIVE_R04,
 FLOMOTION_R01,
 FLOMOTION_R02,
 FLOMOTION_TERMINAL_R07,
 FLOMOTION_TERMINAL_R08,
 FLOMOTION_VELULARI_R09,
 ALONZ_X,
 ALONZ_Y,
 Z_CLINED_Z_AXILOTL,
 I_SPACE_A3,
 I_SPACE_B3,
 I_SPACE_C3,
 FREQUENCY_DISTRIBUTION,
 SOUNDWAVE,
 LAMBDA,
 Z_CLINE,
 RF,
 LISP,
 CROCODILE,
 ALIGATOR,
 ARCARC,
 PIPI,
 GOLDEN,
 VAMPIRE,
 BIOFIZZ_PROFILE_R32,
 BIOFIZZ_ARRI_XX_R32,
 COUNT
};
inline constexpr unsigned feature_count=static_cast<unsigned>(Feature::COUNT);
inline constexpr const char* feature_name[feature_count]={
 "ALONZ_ROOM",
 "ARRI_AREA_R28",
 "ARRI_BIRD_CHILD_MAP_R18",
 "ARRI_BIRD_ROOT_BRIDGE_R20",
 "ARRI_BIRD_TWIN_WEIGHT_MAP_R19",
 "ARRI_BLOCK_PUZZLE_ASSIST_R16",
 "ARRI_BLOCK_PUZZLE_R15",
 "ARRI_DEDUPLEX_SNR_R23",
 "ARRI_DIRECTORY_R21",
 "ARRI_DUPLOT_MEOSIS_ZCLINE_R24",
 "ARRI_EVENT_HORIZON_R22",
 "ARRI_E_JIG_SNR_SEQUENCE_R25",
 "ARRI_HEDGEHOG_R28",
 "ARRI_RATIONAL_D_R30",
 "ARRI_REASONABLE_R31",
 "ARRI_SHADOW_MITOSIS_R27",
 "ARRI_SHADOW_R26",
 "ARRI_SHARD_FRAGMENT_VOXEL_R21",
 "ARRI_TPS_R29",
 "ARRI_VOXUM_R17",
 "BIOFIZZ_ARRI_XX_R28",
 "BIOFIZZ_ARRI_XX_R29",
 "BIOFIZZ_ARRI_XX_R31",
 "BIOFIZZ_AXYZY_G_R01",
 "BIOFIZZ_C7",
 "BIOFIZZ_CROWN_C7_R01",
 "BIOFIZZ_CROWN_R01",
 "BIOFIZZ_CROWN_R02",
 "BIOFIZZ_CROWN_R03",
 "BIOFIZZ_DISTORTION_R01",
 "BIOFIZZ_ENGINE2D3D_R01",
 "BIOFIZZ_EXCHANGE_XX_R05",
 "BIOFIZZ_FLEC_R01",
 "BIOFIZZ_FLEC_R02",
 "BIOFIZZ_FLEC_R03",
 "BIOFIZZ_FLEC_R04",
 "BIOFIZZ_FLEC_R05",
 "BIOFIZZ_FLEC_R06_ACOUSTICS",
 "BIOFIZZ_FLEC_R06_BOUNDARY",
 "BIOFIZZ_FLEC_R06_EM",
 "BIOFIZZ_FLEC_R06_HYDRO",
 "BIOFIZZ_FLEC_R06_INTEGRATION",
 "BIOFIZZ_FLEC_R06_MATH",
 "BIOFIZZ_FLEC_R07_AUDIT",
 "BIOFIZZ_FLEC_R07_MEMORY",
 "BIOFIZZ_FLEC_R07_NATIVE",
 "BIOFIZZ_FLEC_R07_ORACLE",
 "BIOFIZZ_FLEC_R07_SCHEDULER",
 "BIOFIZZ_FLEC_R08_AUDIT",
 "BIOFIZZ_FLEC_R08_DISPATCH",
 "BIOFIZZ_FLEC_R08_PHYSICS",
 "BIOFIZZ_FLEC_R08_RESOURCE",
 "BIOFIZZ_FLEC_R09_DISPATCH",
 "BIOFIZZ_FLEC_R09_EQUSIQUE",
 "BIOFIZZ_FLEC_R09_EQUSIQUE_V02",
 "BIOFIZZ_FLEC_R09_JACKET_COREAO",
 "BIOFIZZ_FLEC_R09_JACKET_HARMONY",
 "BIOFIZZ_FLEC_R09_LISP_MATRIX",
 "BIOFIZZ_FLEC_R09_MILDRID",
 "BIOFIZZ_FLEC_R09_PAULASPASTAR",
 "BIOFIZZ_FLEC_R09_QUBIC_TENURE_V02",
 "BIOFIZZ_FLEC_R09_RHYME",
 "BIOFIZZ_FLEC_R09_RHYME_BIOFIZZ",
 "BIOFIZZ_FLEC_R09_SAVON",
 "BIOFIZZ_FLEC_R09_SOUNDSTAR",
 "BIOFIZZ_FLEC_R09_SVINGVINE_TEXT_DELAY",
 "BIOFIZZ_FLEC_R09_TASTE",
 "BIOFIZZ_FLOMOTION_XX_R01",
 "BIOFIZZ_FLOMOTION_XX_R02",
 "BIOFIZZ_INERTIA_XX_R06",
 "BIOFIZZ_JOINT_R01",
 "BIOFIZZ_KITCHEN_PHY_R01",
 "BIOFIZZ_MOSFETTING_R01",
 "BIOFIZZ_NEIGHBORHOOD_R10",
 "BIOFIZZ_ORGANISMS_R01",
 "BIOFIZZ_PRECISION_XX_R03",
 "BIOFIZZ_PROGRESSIVE_XX_R04",
 "BIOFIZZ_TERMINAL_XX_R07",
 "BIOFIZZ_TERMINAL_XX_R08",
 "BIOFIZZ_TINASTAR_R01",
 "BIOFIZZ_TPS_ZED_R10",
 "BIOFIZZ_TRANSPORT_RING_R10",
 "BIOFIZZ_TRICENTENNIAL_FICTION",
 "BIOFIZZ_VECTORLONGA_ARRI_XX_R12",
 "BIOFIZZ_VECTORLONGA_XX_R11",
 "BIOFIZZ_VECTOR_ACCELERATION_XX_R09",
 "FLOMOTION_ACCELERATION_R09",
 "FLOMOTION_EXCHANGE_R05",
 "FLOMOTION_HYPERNOVA_R03",
 "FLOMOTION_HYPERNOVA_R04",
 "FLOMOTION_INERTIA_R06",
 "FLOMOTION_PRECISION_R03",
 "FLOMOTION_PROGRESSIVE_R04",
 "FLOMOTION_R01",
 "FLOMOTION_R02",
 "FLOMOTION_TERMINAL_R07",
 "FLOMOTION_TERMINAL_R08",
 "FLOMOTION_VELULARI_R09",
 "ALONZ_X",
 "ALONZ_Y",
 "Z_CLINED_Z_AXILOTL",
 "I_SPACE_A3",
 "I_SPACE_B3",
 "I_SPACE_C3",
 "FREQUENCY_DISTRIBUTION",
 "SOUNDWAVE",
 "LAMBDA",
 "Z_CLINE",
 "RF",
 "LISP",
 "CROCODILE",
 "ALIGATOR",
 "ARCARC",
 "PIPI",
 "GOLDEN",
 "VAMPIRE",
 "BIOFIZZ_PROFILE_R32",
 "BIOFIZZ_ARRI_XX_R32"
};
enum class Axis:unsigned {X,Y,Z};
inline constexpr unsigned axes=3,capacity=17;
struct Choice {bool override_enabled{},supine{};};
struct Settings {
 bool supine{}; // false = ALPINE default; true = SUPINE
 Choice feature[feature_count]{};
 Choice axis[feature_count][axes]{};
};
constexpr bool valid(Feature f) noexcept {return static_cast<unsigned>(f)<feature_count;}
constexpr bool valid(Axis a) noexcept {return static_cast<unsigned>(a)<axes;}
constexpr bool effective(const Settings& s,Feature f,Axis a,bool& out) noexcept {
 if(!valid(f)||!valid(a))return false;
 const auto k=static_cast<unsigned>(f),j=static_cast<unsigned>(a);
 const auto t=s.feature[k],v=s.axis[k][j];
 out=v.override_enabled?v.supine:t.override_enabled?t.supine:s.supine;return true;
}
constexpr bool set_feature(Settings& s,Feature f,Choice c) noexcept {
 if(!valid(f))return false;
 s.feature[static_cast<unsigned>(f)]=c;return true;
}
constexpr bool set_axis(Settings& s,Feature f,Axis a,Choice c) noexcept {
 if(!valid(f)||!valid(a))return false;
 s.axis[static_cast<unsigned>(f)][static_cast<unsigned>(a)]=c;return true;
}
struct Scope {U lab{},source{},protocol{},revision{};};
constexpr bool valid(Scope s) noexcept {return s.lab&&s.source&&s.protocol&&s.revision;}
struct Context {Scope scope{};Feature feature{};Axis axis{};bool supine{};};
constexpr bool bind(const Settings& s,Scope scope,Feature f,Axis a,Context& out) noexcept {
 bool mode{};if(!valid(scope)||!effective(s,f,a,mode))return false;
 out={scope,f,a,mode};return true;
}
// Unit tag is an explicit caller-declared unit/tick convention, not calibration.
// Counts/weights are supplied planning inputs, not observations.
inline constexpr I bound=1000000000000LL;
inline constexpr unsigned max_weight=1000;
struct SweepRequest {
 U unit{};I center{},spread{},minimum{},maximum{};unsigned count{};
 unsigned weight[capacity]{};
};
struct Rational {I n{};U d{};};
struct Sweep {
 Context context{};SweepRequest request{};
 Rational sample[capacity]{},weighted_center{};
 U weight_total{};unsigned count{};
};
constexpr bool bounded(I v) noexcept {return v>=-bound&&v<=bound;}
constexpr Status plan(const Settings& settings,Scope scope,Feature feature,Axis axis,
 const SweepRequest& q,Sweep& out) noexcept {
 Sweep r{};
 if(!bind(settings,scope,feature,axis,r.context)||!q.unit||
 !bounded(q.center)||!bounded(q.spread)||q.spread<0||
 !bounded(q.minimum)||!bounded(q.maximum)||q.minimum>q.maximum||
 q.center<q.minimum||q.center>q.maximum||
 q.count<3||q.count>capacity||!(q.count&1u))return Status::REJECTED;
 const I n=static_cast<I>(q.count-1),den=2*n,scale=r.context.supine?4:1;
 I weighted=0;
 for(unsigned j=0;j<capacity;++j){
  const unsigned w=q.weight[j];
  if(w>max_weight||(j>=q.count&&w))return Status::REJECTED;
  if(j>=q.count)continue;
  const I num=q.center*den+q.spread*scale*(2*static_cast<I>(j)-n);
  if(num<q.minimum*den||num>q.maximum*den)return Status::HOLD;
  r.sample[j]={num,static_cast<U>(den)};
  weighted+=num*static_cast<I>(w);r.weight_total+=w;
 }
 if(!r.weight_total)return Status::REJECTED;
 r.weighted_center={weighted,static_cast<U>(den)*r.weight_total};
 r.request=q;r.count=q.count;out=r;return Status::PASS;
}
// Always a fresh projection from the same reference, never scale a prior output.
// t = twice the reference squared radius; denominator 8 common to both modes.
constexpr bool radius2(bool supine,I t,Rational& out) noexcept {
 if(t<=0||t>4096)return false;
 out={supine?16*t:t,8};return true;
}
constexpr bool inside(bool supine,I x,I y,I t) noexcept {
 if(x<-1004||x>1004||y<-1004||y>1004||t<=0||t>4096)return false;
 return 8*(x*x+y*y)<=(supine?16*t:t)*1048576LL;
}
static_assert(32LL*bound*max_weight*capacity<9223372036854775807LL);
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
