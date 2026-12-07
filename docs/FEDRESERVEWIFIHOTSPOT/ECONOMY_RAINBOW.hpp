// SPDX-License-Identifier: 0BSD
#pragma once
#include "ECONOMY_COREAO.hpp"
namespace ECONOMY_COREAO::RAINBOW {
enum class Channel:unsigned char { costing,politicking,housing,mobility,health,energy,debt,resources,evidence };
struct Band {Channel channel; U source;};
inline constexpr Channel spectrum[]{Channel::costing,Channel::politicking,Channel::housing,Channel::mobility,Channel::health,Channel::energy,Channel::debt,Channel::resources,Channel::evidence};
struct Ratio {U numerator,denominator;};
// ECONOMY-FUSION-SIGMA-E-V2: user-selected economic admission threshold.
// Source: shared/sigma_e_redaxualchoice.hpp expected_term = 3/256.
// Historical 11/1000 gate retained in Git history; not comparable as same protocol.
inline constexpr Ratio sigma_e_threshold{3,256};
// Bounded products are exact; invalid or missing evidence fails closed.
constexpr bool threshold(Ratio r) noexcept {
 return r.denominator!=0&&r.denominator<=1000000000000000ULL&&
 r.numerator<=r.denominator&&256ULL*r.numerator>=3ULL*r.denominator;
}
namespace COSTING {
struct Witness {I core,yin,yang,airgap,balance;bool valid;};
constexpr Witness evaluate(FRAUD::Input x) noexcept {
 const auto w=FRAUD::COREAO(x);
 if(!w.valid)return {};
 return {w.core,x.got.cents,w.yang,w.yin,w.balance,true};
}
}
namespace POLITICKING {
struct PublicAccount {Amount opening,revenue,financing,services,principal,interest,other;};
constexpr HOUSEHOLD::Result evaluate(PublicAccount x) noexcept {
 const Amount rows[]{x.opening,x.revenue,x.financing,x.services,x.principal,x.interest,x.other};
 for(unsigned i=0;i<7;++i){
  if(!valid(rows[i])||!same(rows[0].evidence,rows[i].evidence))return {};
  for(unsigned j=0;j<i;++j)if(rows[i].evidence.receipt==rows[j].evidence.receipt)return {};
 }
 return {x.opening.cents+x.revenue.cents+x.financing.cents-x.services.cents-x.principal.cents-x.interest.cents-x.other.cents,true};
}
}
enum class Decision:unsigned char {hold,synthetic_pass};
struct Input {Band bands[9];Ratio score;bool reconciled;bool distinct_scopes;bool independent_review;State state;};
constexpr Decision FUSION(Input x) noexcept {
 if(!threshold(x.score)||!x.reconciled||!x.distinct_scopes||!x.independent_review||x.state!=State::synthetic)return Decision::hold;
 for(unsigned i=0;i<9;++i){
  if(x.bands[i].channel!=spectrum[i]||!x.bands[i].source)return Decision::hold;
  for(unsigned j=0;j<i;++j)if(x.bands[i].source==x.bands[j].source)return Decision::hold;
 }
 return Decision::synthetic_pass;
}
// No measured score definition, empirical promotion or monetary summation yet.
// Distinct source IDs do not establish statistical independence.
static_assert(!threshold({10,1000}));
static_assert(!threshold({11,1000}));
static_assert(!threshold({1171874,100000000}));
static_assert(threshold({1171875,100000000}));
static_assert(threshold({1171876,100000000}));
static_assert(threshold({12,1000}));
static_assert(threshold({3,256}));
static_assert(!threshold({0,0}));
static_assert(!threshold({2,1}));
constexpr Input fixture(Ratio r) noexcept {
 Input x{};for(unsigned i=0;i<9;++i)x.bands[i]={spectrum[i],i+1};
 x.score=r;x.reconciled=true;x.distinct_scopes=true;x.independent_review=true;x.state=State::synthetic;return x;
}
static_assert(FUSION(fixture({11,1000}))==Decision::hold);
static_assert(FUSION(fixture(sigma_e_threshold))==Decision::synthetic_pass);
static_assert(FUSION(fixture({10,1000}))==Decision::hold);
constexpr bool negative_fixture() noexcept {
 auto x=fixture({3,256});x.bands[1].source=x.bands[0].source;
 if(FUSION(x)!=Decision::hold)return false;
 x=fixture({3,256});x.independent_review=false;
 if(FUSION(x)!=Decision::hold)return false;
 x=fixture({3,256});x.state=State::observed;
 return FUSION(x)==Decision::hold;
}
static_assert(negative_fixture());
}
