// SPDX-License-Identifier: 0BSD
#pragma once
#include "TRYSTED.hpp"
namespace SWE::BIOLOGY::FOLDINGDATUM {
namespace T=::SWE::TRYSTED;
inline constexpr char SERIALIZED[]="FOLDINGDATUM|SOURCE>TRANSCRIBE>EXPRESS>FOLD>UNFOLD>CHEEK";
inline constexpr char PROVENANCE[]="shared/TRYSTED.hpp|61db1c850d09cd85da4f4907327da9788e6087c1";
// Reuse the existing nine-source genetics/psychology/expression registry.
// Abstract permutation laboratory, not a model of molecular physics.
static_assert(HUMANISM_COREAO::BLEND(T::SOURCES));
struct DATUM { unsigned token; unsigned long long origin; unsigned position; };
struct EXPRESSED { T::OUTPUT original; DATUM folded[3]; bool valid; };
constexpr bool VALID(T::OUTPUT s) noexcept {
 auto r=T::REDUCTAZE(s.original[0],s.original[1],s.mask);
 if(!s.valid||!r.valid)return false;
 for(unsigned i=0;i<3;++i)
  if(s.token[i]!=r.token[i]||s.origin[i]!=r.origin[i])return false;
 return true;
}
// Fold into a fixed symbolic order, retaining positional provenance.
// The order is a new experimental convention, not a biological prediction.
constexpr EXPRESSED FOLD(T::OUTPUT s) noexcept {
 EXPRESSED e{s,{},false};
 if(!VALID(s))return e;
 constexpr unsigned order[]{0,2,1};
 for(unsigned i=0;i<3;++i){auto j=order[i];e.folded[i]={s.token[j],s.origin[j],j};}
 e.valid=true;return e;
}
constexpr bool CHEEK(const EXPRESSED& e) noexcept {
 if(!e.valid||!VALID(e.original))return false;
 unsigned seen=0;
 for(const auto& d:e.folded){
  if(d.position>=3)return false;
  const unsigned bit=1u<<d.position;
  if(seen&bit)return false;
  seen|=bit;
  if(d.token!=e.original.token[d.position]||d.origin!=e.original.origin[d.position])return false;
 }
 return seen==7;
}
struct RESTORED { DATUM linear[3]; bool valid; };
constexpr RESTORED UNFOLD(const EXPRESSED& e) noexcept {
 RESTORED r{};
 if(!CHEEK(e))return r;
 for(const auto& d:e.folded)r.linear[d.position]=d;
 r.valid=true;return r;
}
constexpr bool PRACTUM() noexcept {
 for(unsigned i=0;i<8;++i){
  auto e=FOLD(T::FIXTURE.route[i]);auto r=UNFOLD(e);
  if(!r.valid)return false;
  for(unsigned j=0;j<3;++j)
   if(r.linear[j].token!=e.original.token[j]||r.linear[j].origin!=e.original.origin[j])return false;
 }
 return true;
}
inline constexpr auto EXAMPLE=FOLD(T::FIXTURE.route[5]);
static_assert(EXAMPLE.valid&&EXAMPLE.folded[0].token==4&&EXAMPLE.folded[1].token==6&&EXAMPLE.folded[2].token==2);
static_assert(PRACTUM());
constexpr bool NEGATIVE() noexcept {
 auto e=EXAMPLE;e.folded[1].origin=99;
 if(CHEEK(e)||UNFOLD(e).valid)return false;
 e=EXAMPLE;e.folded[1]=e.folded[0];
 if(CHEEK(e))return false;
 auto s=T::FIXTURE.route[5];s.token[0]=99;
 return !FOLD(s).valid&&!FOLD(T::REDUCTAZE(s.original[0],s.original[1],8)).valid;
}
static_assert(NEGATIVE());
inline constexpr bool TRANSCRIPTION_SIMULATED=false;
inline constexpr bool PROTEIN_FUNCTION_ESTABLISHED=false;
inline constexpr bool BIOLOGICAL_FOLDING_SIMULATED=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
