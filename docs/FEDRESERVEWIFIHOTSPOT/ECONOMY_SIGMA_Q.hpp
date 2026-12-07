// SPDX-License-Identifier: 0BSD
#pragma once
#include "ECONOMY_RAINBOW.hpp"
#include "../PHYSICS_LAB/COREAO.hpp"
namespace ECONOMY_COREAO::SIGMA_Q {
using JEWELS=COOKBOOK_PHYSICS::JEWELS;
using RAINBOW::Ratio;
inline constexpr U scale=1000000000ULL;
// LONGAS preserves ordered source coordinates, not merely their sum.
// Scores are normalized synthetic integers in [0,scale].
// Time coordinates are normalized to [0,scale]; full coverage required.
struct LONGAS {U position,score,receipt;};
struct Witness {Ratio sigma_d;U sigma;bool sigma_z,valid;};
template<unsigned N> constexpr Witness evaluate(const LONGAS (&p)[N],JEWELS e) noexcept {
 if(N<2||N>64||p[0].position!=0||p[N-1].position!=scale||
 !COOKBOOK_PHYSICS::balanced(e))return {};
 U area=0,sum=0;
 for(unsigned i=0;i<N;++i){
  if(p[i].position>scale||p[i].score>scale||!p[i].receipt)return {};
  for(unsigned j=0;j<i;++j)if(p[i].receipt==p[j].receipt)return {};
  sum+=p[i].score;
  if(i){
   if(p[i].position<=p[i-1].position)return {};
   area+=(p[i].position-p[i-1].position)*(p[i].score+p[i-1].score);
  }
 }
 // Exact rational area; no division or discarded residual.
 // Maximum numerator and denominator 2e18; compare using quotient
 // and remainder against the dyadic threshold, avoiding overflow.
 return {{area,2ULL*scale*scale},sum,true,true};
}
constexpr bool admission(Ratio r) noexcept {
 if(!r.denominator||r.numerator>r.denominator)return false;
 // ceil(3*D/256) without multiplying an unbounded denominator.
 const U q=r.denominator/256ULL,rem=r.denominator%256ULL;
 const U minimum=3ULL*q+(3ULL*rem+255ULL)/256ULL;
 return r.numerator>=minimum;
}
// Compare without coercing the exact integrated ratio into the V2 bounded input.
// V3 is a separate synthetic protocol. Preserve all nine bands and review flags.
template<unsigned N> constexpr RAINBOW::Decision FUSION(const LONGAS (&p)[N],JEWELS e,RAINBOW::Input context) noexcept {
 const auto w=evaluate(p,e);
 if(!w.valid||!w.sigma_z||!admission(w.sigma_d))return RAINBOW::Decision::hold;
 // The caller's score must not override the integrated score.
 // Use V2 solely for its independent band/context checks.
 context.score=RAINBOW::sigma_e_threshold;
 return RAINBOW::FUSION(context);
}
namespace validation {
inline constexpr LONGAS p[]{{0,10000000,1},{500000000,15000000,2},{1000000000,10000000,3}};
inline constexpr JEWELS j{0,100,60,40};
inline constexpr auto w=evaluate(p,j);
static_assert(w.valid&&w.sigma_z&&w.sigma==35000000);
static_assert(w.sigma_d.numerator==25000000000000000ULL);
static_assert(w.sigma_d.denominator==2000000000000000000ULL);
static_assert(admission(w.sigma_d));
static_assert(admission({3,256}));
static_assert(!admission({1171874,100000000}));
static_assert(!evaluate(p,{0,100,61,40}).valid);
static_assert(FUSION(p,j,RAINBOW::fixture({0,1}))==RAINBOW::Decision::synthetic_pass);
inline constexpr LONGAS low[]{{0,11000000,1},{1000000000,11000000,2}};
static_assert(FUSION(low,j,RAINBOW::fixture({1,1}))==RAINBOW::Decision::hold);
}
}
// Exploratory local meanings of SIGMA-Q and SIGMA-Z, distinct from SIGMA_Q64_XOR.
// JEWELS fixture is independent physical-unit bookkeeping, not money conversion.
// Caller supplies source receipts and scope evidence; no authentication implied.
// No observed-data qualification, native execution or particle fusion claimed.
