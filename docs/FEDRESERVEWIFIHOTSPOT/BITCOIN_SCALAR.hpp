/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace FEDRESERVEWIFIHOTSPOT::BITCOIN_SCALAR {
using U=unsigned long long;
static_assert(sizeof(U)==8);
inline constexpr U SATOSHIS_PER_BTC=100000000ULL;
inline constexpr U MAX=~U{0};
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS:unsigned { HOLD,PASS,REJECTED };
enum class EVIDENCE:unsigned { MISSING,VERIFIED,CONTRADICTED };
enum class COST:unsigned { ENERGY,HARDWARE,OPERATIONS,TRANSPORT,OTHER };
struct INPUT {
 U window{},currency{},satoshis{},issuance_source{};
 EVIDENCE issuance{};
 struct ENTRY {U cents{},source{};EVIDENCE evidence{};} cost[5]{};
};
struct RATIO {U numerator{},denominator{1};};
struct RESULT {RATIO cents_per_btc{};U total_cents{};STATUS status{STATUS::HOLD};};
constexpr U GCD(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr RESULT SCALAR(const INPUT& x) noexcept {
 bool missing=false,bad=false;U sum=0;
 if(!x.window||!x.currency)bad=true;
 if(x.issuance==EVIDENCE::MISSING)missing=true;
 else if(x.issuance!=EVIDENCE::VERIFIED||!x.issuance_source||!x.satoshis)bad=true;
 for(unsigned i=0;i<5;++i){
  const auto& c=x.cost[i];
  if(c.evidence==EVIDENCE::MISSING){missing=true;continue;}
  if(c.evidence!=EVIDENCE::VERIFIED||!c.source){bad=true;continue;}
  for(unsigned j=0;j<i;++j)
   if(x.cost[j].evidence==EVIDENCE::VERIFIED&&x.cost[j].source==c.source)bad=true;
  if(c.cents>MAX-sum)bad=true;else sum+=c.cents;
 }
 if(bad)return {{},0,STATUS::REJECTED};
 if(missing)return {};
 U n=sum,d=x.satoshis,k=SATOSHIS_PER_BTC;
 U g=GCD(n,d);n/=g;d/=g;
 g=GCD(k,d);k/=g;d/=g;
 if(n>MAX/k)return {{},0,STATUS::REJECTED};
 return {{n*k,d},sum,STATUS::PASS};
}
// Production cost per newly issued BTC, not market price, intrinsic value,
// collateral, or a weighted national currency basket. Fees excluded from issuance.
// Currency is a caller-defined cent-denominated numeraire; all entries same
// window and currency by contract. IDs do not authenticate observations.
constexpr INPUT FIXTURE() noexcept {
 INPUT x{};x.window=1;x.currency=1;x.satoshis=200000000;x.issuance_source=9;
 x.issuance=EVIDENCE::VERIFIED;
 x.cost[0]={300000,1,EVIDENCE::VERIFIED};
 x.cost[1]={100000,2,EVIDENCE::VERIFIED};
 x.cost[2]={50000,3,EVIDENCE::VERIFIED};
 x.cost[3]={20000,4,EVIDENCE::VERIFIED};
 x.cost[4]={7666,5,EVIDENCE::VERIFIED};
 return x;
}
constexpr bool FIXTURES() noexcept {
 auto x=FIXTURE();auto r=SCALAR(x);
 if(r.status!=STATUS::PASS||r.cents_per_btc.numerator!=238833||r.cents_per_btc.denominator!=1)return false;
 x.satoshis=300000000;r=SCALAR(x);
 if(r.status!=STATUS::PASS||r.cents_per_btc.numerator!=477666/3||r.cents_per_btc.denominator!=1)return false;
 x=FIXTURE();x.satoshis=700000000;r=SCALAR(x);
 if(r.status!=STATUS::PASS||r.cents_per_btc.numerator!=477666||r.cents_per_btc.denominator!=7)return false;
 x=FIXTURE();x.cost[0].evidence=EVIDENCE::MISSING;if(SCALAR(x).status!=STATUS::HOLD)return false;
 x.cost[1].evidence=EVIDENCE::CONTRADICTED;if(SCALAR(x).status!=STATUS::REJECTED)return false;
 x=FIXTURE();x.satoshis=0;if(SCALAR(x).status!=STATUS::REJECTED)return false;
 x=FIXTURE();x.cost[1].source=1;if(SCALAR(x).status!=STATUS::REJECTED)return false;
 x=FIXTURE();x.cost[0].cents=MAX;if(SCALAR(x).status!=STATUS::REJECTED)return false;
 x=FIXTURE();x.satoshis=1;x.cost[0].cents=MAX/2;if(SCALAR(x).status!=STATUS::REJECTED)return false;
 return true;
}
static_assert(FIXTURES());
}
