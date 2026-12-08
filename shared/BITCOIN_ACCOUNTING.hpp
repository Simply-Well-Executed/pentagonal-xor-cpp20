// SPDX-License-Identifier: 0BSD
#pragma once
#include "ECONOMY.hpp"
namespace SWE::BITCOIN_ACCOUNTING {
using U=unsigned long long;
using I=long long;
inline constexpr U SAT=100000000ULL, EPOCH=210000ULL, CAP=2099999997690000ULL;
constexpr U SUBSIDY(U height) noexcept {
 const U era=height/EPOCH;
 return era>=33?0:(50*SAT)>>era;
}
// Scheduled maximum issuance, including unspendable genesis; not circulating supply.
constexpr U ISSUANCE(U height) noexcept {
 U total=0;
 for(U era=0;era<33;++era){
  const U first=era*EPOCH;
  if(height<first)break;
  const U offset=height-first;
  total+=(offset>=EPOCH-1?EPOCH:offset+1)*SUBSIDY(first);
 }return total;
}
enum class KIND:unsigned char { unknown, observed, derived, synthetic, bootstrap };
struct SOURCE {U receipt,root,scope,revision;KIND kind;};
constexpr bool VALID(SOURCE s) noexcept {
 return s.receipt&&s.root&&s.scope&&s.revision&&s.kind>=KIND::observed&&s.kind<=KIND::bootstrap;
}
enum class LINEAGE:unsigned char { HOLD, SHARED_ROOT, RESAMPLED, DISTINCT_DECLARED };
constexpr LINEAGE COMPARE(SOURCE a,SOURCE b) noexcept {
 if(!VALID(a)||!VALID(b)||a.scope!=b.scope||a.revision!=b.revision)return LINEAGE::HOLD;
 if(a.kind==KIND::bootstrap||b.kind==KIND::bootstrap)return LINEAGE::RESAMPLED;
 if(a.root==b.root||a.receipt==b.receipt)return LINEAGE::SHARED_ROOT;
 return LINEAGE::DISTINCT_DECLARED;
}
struct BLOCK {U height,opening,inputs,outputs,fees,coinbase,closing;SOURCE source;};
struct WITNESS {I fee_variance,supply_variance;U subsidy,maximum_reward,unclaimed;bool valid,balanced;};
// Model non-coinbase inputs/outputs and total coinbase outputs; scope is gross
// cumulative claimed issuance net of unclaimed fees, NOT UTXO or spendable supply.
constexpr WITNESS RECONCILE(BLOCK b) noexcept {
 if(!VALID(b.source)||b.opening>CAP||b.closing>CAP||b.inputs>CAP||b.outputs>CAP||
 b.fees>CAP||b.coinbase>CAP||b.inputs<b.outputs)return {};
 if(b.height==0?b.opening!=0:b.opening>ISSUANCE(b.height-1))return {};
 const U subsidy=SUBSIDY(b.height), reward=subsidy+b.fees;
 if(b.coinbase>reward)return {};
 const I fee=static_cast<I>(b.inputs-b.outputs)-static_cast<I>(b.fees);
 const I expected=static_cast<I>(b.opening)+static_cast<I>(b.coinbase)-static_cast<I>(b.fees);
 const I delta=static_cast<I>(b.closing)-expected;
 return {fee,delta,subsidy,reward,reward-b.coinbase,true,fee==0&&delta==0&&expected>=0&&b.closing<=ISSUANCE(b.height)};
}
struct RATIO {U numerator,denominator;bool valid;};
constexpr RATIO SHARE(U holding,U supply) noexcept {
 return {holding,supply,supply>0&&supply<=CAP&&holding<=supply};
}
// Exact dilution for unchanged holding: relative share loss = (after-before)/after.
constexpr RATIO DILUTION(U before,U after) noexcept {
 return before&&before<=after&&after<=CAP?RATIO{after-before,after,true}:RATIO{};
}
// Exact integer population variance numerator: sum (xi-xj)^2 / n^2.
// Bound 100 observations at 1e7 units to guarantee 64-bit safety.
struct VARIANCE {U numerator,denominator;bool valid;};
template<unsigned N> constexpr VARIANCE VAR(const I (&v)[N]) noexcept {
 if(N==0||N>100)return {};
 U sum=0;
 for(unsigned i=0;i<N;++i)if(v[i]<-10000000||v[i]>10000000)return {};
 for(unsigned i=0;i<N;++i)for(unsigned j=0;j<i;++j){
  const I d=v[i]-v[j];sum+=static_cast<U>(d*d);
 }
 return {sum,static_cast<U>(N)*N,true};
}
namespace FIXTURE {
constexpr SOURCE a{1,1,1,1,KIND::synthetic}, b{2,1,1,1,KIND::bootstrap};
static_assert(SUBSIDY(0)==5000000000ULL&&SUBSIDY(EPOCH)==2500000000ULL);
static_assert(ISSUANCE(~U{0})==CAP);
static_assert(RECONCILE({0,0,0,0,0,50*SAT,50*SAT,a}).balanced);
constexpr BLOCK x{1,50*SAT,100,90,10,50*SAT+10,100*SAT,a};
static_assert(RECONCILE(x).balanced);
static_assert(RECONCILE({1,50*SAT,100,90,9,50*SAT+9,100*SAT,a}).fee_variance==1);
static_assert(!RECONCILE({1,50*SAT,100,90,10,50*SAT+11,100*SAT,a}).valid);
static_assert(DILUTION(50,100).numerator==50&&DILUTION(50,100).denominator==100);
static_assert(COMPARE(a,b)==LINEAGE::RESAMPLED);
static_assert(COMPARE(a,{2,1,1,1,KIND::derived})==LINEAGE::SHARED_ROOT);
static_assert(COMPARE(a,{2,2,1,1,KIND::observed})==LINEAGE::DISTINCT_DECLARED);
constexpr I v[]{-1,0,1};
static_assert(VAR(v).numerator==6&&VAR(v).denominator==9);
constexpr I w[]{4,4,4};
static_assert(VAR(w).numerator==0);
}
}
