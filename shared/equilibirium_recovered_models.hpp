/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "crossbind.hpp"

namespace swe::mathematical_models::WINKLE::uncertainty {
namespace AD=adaptive;
struct EXACT_VARIANCE { U numerator,denominator[3];bool valid; };
struct MOMENTS { RATIO mean; EXACT_VARIANCE variance; U concentration; bool valid; };
constexpr U gcd(U a,U b) noexcept {while(b){const U r=a%b;a=b;b=r;}return a;}
constexpr EXACT_VARIANCE reduce(EXACT_VARIANCE v) noexcept {
 if(!v.valid||!v.denominator[0]||!v.denominator[1]||!v.denominator[2])return {};
 for(unsigned i=0;i<3;++i){const U g=gcd(v.numerator,v.denominator[i]);v.numerator/=g;v.denominator[i]/=g;}
 return v;
}
constexpr MOMENTS calculate(AD::MECHANISM m,const AD::QUALIFIED_HISTORY& h) noexcept {
 const auto mean=AD::estimate(m,h);if(!mean.valid)return {};
 const U a=h.prior.alpha+h.history.successes,b=h.prior.beta+h.history.failures,t=a+b;
 return {mean,reduce({a*b,{t,t,t+1},true}),t,true};
}
constexpr auto u=calculate(AD::A.mechanism,AD::A);
static_assert(u.valid&&u.mean.numerator==6&&u.mean.denominator==12&&u.variance.numerator==1&&u.variance.denominator[0]*u.variance.denominator[1]*u.variance.denominator[2]==52);
constexpr bool max_fixture() noexcept {auto h=AD::A;h.prior.alpha=h.prior.beta=h.history.successes=h.history.failures=LIMIT;const auto m=calculate(h.mechanism,h);return m.valid&&m.concentration==4000000&&m.variance.numerator==1;}
static_assert(max_fixture());
// Conservative rational Cantelli bound: threshold q=p/d, error <=1/(1+k^2)
// when mean-q >= k*sqrt(variance). Small bounded domain for checked products.
enum class THRESHOLD:unsigned char { HOLD,BELOW,MEETS };
constexpr bool mul(U a,U b,U& out) noexcept {if(b&&a>~U{0}/b)return false;out=a*b;return true;}
constexpr THRESHOLD threshold(const MOMENTS& m,U p,U d,U k) noexcept {
 if(!m.valid||!m.mean.valid||!m.variance.valid||!m.mean.denominator||!d||p>d||!k)return THRESHOLD::HOLD;
 U x{},y{};if(!mul(m.mean.numerator,d,x)||!mul(p,m.mean.denominator,y))return THRESHOLD::HOLD;
 if(x<=y)return THRESHOLD::BELOW;
 U left=x-y,right=m.variance.numerator;
 if(!mul(left,left,left)||!mul(right,k,right)||!mul(right,k,right)||
    !mul(right,d,right)||!mul(right,d,right)||!mul(right,m.mean.denominator,right)||
    !mul(right,m.mean.denominator,right))return THRESHOLD::HOLD;
 for(U factor:m.variance.denominator)if(!factor||!mul(left,factor,left))return THRESHOLD::HOLD;
 return left>=right?THRESHOLD::MEETS:THRESHOLD::BELOW;
}
static_assert(threshold(u,1,4,1)==THRESHOLD::MEETS);
}

namespace swe::mathematical_models::WINKLE::versioned {
namespace AD=adaptive;
enum class OUTCOME:unsigned char{UNKNOWN,SUCCESS,FAILURE};
struct EVENT {AD::MECHANISM mechanism;U sequence,predecessor,receipt,author,reviewer;OUTCOME outcome;bool reviewed;};
struct HISTORY_NODE {AD::QUALIFIED_HISTORY snapshot;U sequence,predecessor,receipt;};
struct TRANSITION {HISTORY_NODE next;bool accepted;};
constexpr TRANSITION advance(const HISTORY_NODE& old,const EVENT& e) noexcept {
 const auto& h=old.snapshot;
 if(!AD::estimate(h.mechanism,h).valid||!old.sequence||!old.receipt||old.sequence==~U{0}||
 !AD::same(h.mechanism,e.mechanism)||e.sequence!=old.sequence+1||e.predecessor!=old.receipt||
 !e.receipt||e.receipt==old.receipt||!e.author||!e.reviewer||e.author==e.reviewer||!e.reviewed)return {old,false};
 auto n=old;
 if(e.outcome==OUTCOME::SUCCESS){if(n.snapshot.history.successes>=LIMIT)return {old,false};++n.snapshot.history.successes;}
 else if(e.outcome==OUTCOME::FAILURE){if(n.snapshot.history.failures>=LIMIT)return {old,false};++n.snapshot.history.failures;}
 else return {old,false};
 n.sequence=e.sequence;n.predecessor=e.predecessor;n.receipt=e.receipt;
 n.snapshot.source_receipt=e.receipt;n.snapshot.review_receipt=0;n.snapshot.qualification=AD::QUALIFICATION::HOLD;
 return {n,true};
}
constexpr HISTORY_NODE initial{AD::A,1,0,11};
constexpr EVENT event{AD::A.mechanism,2,11,30,101,104,OUTCOME::SUCCESS,true};
static_assert(advance(initial,event).accepted&&advance(initial,event).next.snapshot.history.successes==3&&initial.snapshot.history.successes==2);
static_assert(!AD::estimate(AD::A.mechanism,advance(initial,event).next.snapshot).valid);
inline constexpr bool RECOVERY_AUTHORIZED=false;
}

namespace swe::mathematical_models::RECOVERY {
namespace W=WINKLE::adaptive;namespace D=::swe::dektana_custody;namespace S=::SWE::scaffold;namespace I=::swe::integrity;
struct WITNESS {W::ADAPTIVE_WITNESS recovery;D::SUMMARY technical;SCAFFOLD::REPORT readiness;I::REPORT integrity;CROSSBIND::REPORT binding;bool execution_authorized;};
constexpr WITNESS inspect(const WINKLE::W::LANDING& landing,const W::REGISTRY& registry,const CROSSBIND::BUNDLE& b,const D::CYCLE& d,const S::MODULE& s,S::U demonstrated,const I::WITNESS& i) noexcept {
 const auto k=b.canonical;return {W::inspect(landing,registry,{k.mechanism,k.revision,k.protocol}),D::INSPECT(d),SCAFFOLD::inspect(s.topic,demonstrated),I::INSPECT(i),CROSSBIND::bind(b,registry,landing,d,s,demonstrated,i),false};
}
static_assert(!inspect({},{},{},{},{},0,{}).execution_authorized);
}

namespace swe::mathematical_models::CROSSBIND::EXHAUSTIVE {
constexpr unsigned STATES=512;
constexpr unsigned weight(unsigned m) noexcept {unsigned n=0;for(unsigned i=0;i<9;++i)n+=(m>>i)&1u;return n;}
constexpr KEY generate(KEY k,unsigned m) noexcept {
 if(m>=STATES||!valid(k))return {};
 const auto change=[](U x)constexpr{return x==1?U{2}:U{1};};
 if(m&1)k.mechanism=change(k.mechanism);if(m&2)k.revision=change(k.revision);if(m&4)k.protocol=change(k.protocol);
 if(m&8)k.discovery=change(k.discovery);if(m&16)k.baseline=change(k.baseline);if(m&32)k.candidate=change(k.candidate);
 if(m&64)k.scope=change(k.scope);if(m&128)k.history_head=change(k.history_head);if(m&256)k.generation=change(k.generation);return k;
}
constexpr bool validate() noexcept {
 unsigned hist[10]{};constexpr unsigned expected[10]={1,9,36,84,126,126,84,36,9,1};
 for(unsigned m=0;m<STATES;++m){const auto k=generate(K,m);++hist[weight(m)];
 if(!valid(k)||difference(K,k)!=m||difference(k,K)!=m||match(K,k)!=(m==0)||weight(m)+weight(m^511)!=9)return false;}
 for(unsigned i=0;i<10;++i)if(hist[i]!=expected[i])return false;return true;
}
constexpr bool domains(unsigned d) noexcept {
 for(unsigned m=0;m<STATES;++m){auto b=fixture();b.witnesses[d].key=generate(K,m);const auto r=inspect(b);
 if(r.mismatch[d]!=m||r.execution_authorized||r.hold_domains||r.conflict_domains!=(m?(1u<<d):0u)||r.matched_domains!=(m?(15u^(1u<<d)):15u)||r.state!=(m?STATE::CONFLICT:STATE::MATCH))return false;}return true;
}
static_assert(validate());static_assert(domains(0));static_assert(domains(1));static_assert(domains(2));static_assert(domains(3));
}

namespace swe::mathematical_models::CROSSBIND::TERNARY {
constexpr unsigned STATES=19683,FULL_MASK=511;
enum class TRIT:unsigned char{MATCH,CONFLICT,HOLD};
struct VECTOR {TRIT coordinate[9];};
struct REPORT {unsigned match_mask,conflict_mask,hold_mask;TRIT aggregate;bool valid,execution_authorized;};
constexpr TRIT compare(U a,U b) noexcept {return !a||!b?TRIT::HOLD:a==b?TRIT::MATCH:TRIT::CONFLICT;}
constexpr VECTOR compare(KEY a,KEY b) noexcept {return {{compare(a.mechanism,b.mechanism),compare(a.revision,b.revision),compare(a.protocol,b.protocol),compare(a.discovery,b.discovery),compare(a.baseline,b.baseline),compare(a.candidate,b.candidate),compare(a.scope,b.scope),compare(a.history_head,b.history_head),compare(a.generation,b.generation)}};}
constexpr REPORT inspect(VECTOR v) noexcept {
 REPORT r{};r.aggregate=TRIT::HOLD;
 for(unsigned i=0;i<9;++i){const unsigned bit=1u<<i;switch(v.coordinate[i]){
 case TRIT::MATCH:r.match_mask|=bit;break;case TRIT::CONFLICT:r.conflict_mask|=bit;break;case TRIT::HOLD:r.hold_mask|=bit;break;default:return {};}}
 r.valid=true;r.aggregate=r.conflict_mask?TRIT::CONFLICT:r.hold_mask?TRIT::HOLD:TRIT::MATCH;return r;
}
struct ADDRESS{unsigned value;bool valid;};struct DECODED{VECTOR vector;bool valid;};
constexpr ADDRESS encode(VECTOR v) noexcept {unsigned a=0,p=1;for(auto t:v.coordinate){const auto n=static_cast<unsigned>(t);if(n>2)return {};a+=n*p;p*=3;}return {a,true};}
constexpr DECODED decode(unsigned a) noexcept {if(a>=STATES)return {};DECODED r{};for(auto& t:r.vector.coordinate){t=static_cast<TRIT>(a%3);a/=3;}r.valid=true;return r;}
struct LEDGER{unsigned tested,matches,conflicts,holds,failures;};
constexpr LEDGER validate(unsigned begin,unsigned end) noexcept {
 LEDGER l{};for(unsigned a=begin;a<end;++a){const auto d=decode(a);const auto e=encode(d.vector);const auto r=inspect(d.vector);++l.tested;
 const auto m=r.match_mask,c=r.conflict_mask,h=r.hold_mask;
 if(!d.valid||!e.valid||e.value!=a||!r.valid||r.execution_authorized||(m|c|h)!=FULL_MASK||(m&c)||(m&h)||(c&h))++l.failures;
 if(r.aggregate==TRIT::MATCH)++l.matches;else if(r.aggregate==TRIT::CONFLICT)++l.conflicts;else ++l.holds;}return l;
}
template<unsigned N> struct CHUNK {static constexpr LEDGER value=validate(N*243,(N+1)*243);static_assert(value.tested==243&&value.failures==0);};
template<unsigned N> constexpr LEDGER sum() noexcept {if constexpr(N==0)return CHUNK<0>::value;else {const auto a=sum<N-1>(),b=CHUNK<N>::value;return {a.tested+b.tested,a.matches+b.matches,a.conflicts+b.conflicts,a.holds+b.holds,a.failures+b.failures};}}
constexpr auto RESULT=sum<80>();
static_assert(RESULT.tested==19683&&RESULT.matches==1&&RESULT.conflicts==19171&&RESULT.holds==511&&RESULT.failures==0);
static_assert(compare(0,0)==TRIT::HOLD&&compare(1,2)==TRIT::CONFLICT);
}
