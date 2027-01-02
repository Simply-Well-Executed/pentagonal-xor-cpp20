/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_CRYSTAR_R01.hpp"
namespace {
namespace C=SWE::BIOFIZZ::CRYSTAR_R01;namespace R=C::R;namespace H=C::H;
using W=C::W;using S=C::Status;
bool census() noexcept {
 W total=0LL,good=0LL,bad=0LL,checks=0LL;
 for(W p=3LL;p<=251LL;++p)for(W q=3LL;q<=251LL;++q){
  if(!C::prime(p)||!C::prime(q)||p==q)continue;
  ++total;C::Math m{};
  if(!C::math(p,q,17LL,m)){++bad;continue;}
  C::Math mirror{};if(!C::math(q,p,17LL,mirror)||m.n!=mirror.n||m.lambda!=mirror.lambda||m.d!=mirror.d)return false;
  const W cases[]={0LL,1LL,p,q,m.n-1LL,m.n/2LL};
  for(W x:cases){W c=-1LL,r=-1LL;if(!C::roundtrip(m,x,c,r)||r!=x)return false;++checks;}
  ++good;
 }
 C::Math m{};if(!C::math(61LL,53LL,17LL,m)||m.n!=3233LL||m.lambda!=780LL||m.d!=413LL)return false;
 for(W x=0LL;x<m.n;++x){W c=-1LL,r=-1LL;if(!C::roundtrip(m,x,c,r)||r!=x)return false;}
 W c=-1LL,r=-1LL;if(!C::roundtrip(m,65LL,c,r)||c!=2790LL)return false;
 c=-1LL;r=-1LL;auto forged=m;forged.d+=1LL;
 if(C::roundtrip(forged,65LL,c,r)||c!=-1LL||r!=-1LL||
    C::roundtrip(m,-1LL,c,r)||C::roundtrip(m,m.n,c,r))return false;
 const auto saved=m;
 if(C::math(61LL,61LL,17LL,m)||C::math(9LL,53LL,17LL,m)||C::math(61LL,53LL,2LL,m)||
    C::math(9223372036854775807LL,53LL,17LL,m)||!C::same(m,saved))return false;
 return total==2756LL&&good==2432LL&&bad==324LL&&checks==14592LL;
}
bool bridge() noexcept {
 C::Context c{};c.generation=1ULL;c.profile_source=2ULL;c.salt_tag=7ULL;c.observed=C::S::ALL;
 c.a={3ULL,2LL,61LL};c.b={4ULL,8LL,53LL};
 constexpr R::Input source={4LL,{{{1LL,0LL},{}},{{1LL,0LL},{}},{{1LL,0LL},{}},{{-1LL,0LL},{}}}};
 R::Witness base{};if(R::evaluate(source,base)!=R::Status::candidate_only)return false;
 auto observed=base;observed.joint[0][2].re.a=-1LL;observed.joint[2][0].re.a=-1LL;const auto saved=observed;
 H::MODEL h{};h.generation=1ULL;
 for(W i=0LL;i<5LL;++i)h.station[i].id=static_cast<unsigned>(i+1LL);
 const auto r=C::crystallize(c,17LL,source,base,observed,h);
 if(r.status!=S::candidate_only||r.hypernion_ready||r.math.n!=3233LL||r.context.salt_tag!=7ULL||
    r.hypernion.station[0].p.state!=H::STATE::UNKNOWN||!R::same(r.bivoxum.duplex.disturbed,saved)||
    !R::same(observed,saved))return false;
 auto x=c;x.observed=15U;if(C::crystallize(x,17LL,source,base,observed,h).status!=S::profile_rejected)return false;
 x=c;x.b.source=x.a.source;if(C::crystallize(x,17LL,source,base,observed,h).status!=S::identity_rejected)return false;
 x=c;x.b.prime=61LL;if(C::crystallize(x,17LL,source,base,observed,h).status!=S::arithmetic_rejected)return false;
 x=c;x.b.coordinate=9LL;if(C::crystallize(x,17LL,source,base,observed,h).status!=S::disturbance_rejected)return false;
 auto stale=h;stale.generation=2ULL;
 return C::crystallize(c,17LL,source,base,observed,stale).status==S::hypernion_rejected;
}
}
int main(){return census()&&bridge()&&!C::SECURITY_QUALIFIED&&!C::NATIVE_QUALIFIED&&!C::INDEPENDENT_PENCE&&C::RELEASE_HOLD?0:1;}
