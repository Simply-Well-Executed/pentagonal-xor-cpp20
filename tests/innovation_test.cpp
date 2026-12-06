/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/INNOVATION.hpp"
namespace I=SWE::innovation;
// Frozen proof-of-concept decision oracle. MODEL is test-only.
namespace POC {
struct MODEL { I::AXIS presentation, proportions; I::LOSS loss; };
struct RESULT { I::BIAS bias; I::STATUS status; };
constexpr bool valid(I::AXIS a) {
    using B=I::BIAS;using S=I::STATE;
    if(a.evidence==S::unknown)return a.direction==B::unknown;
    if(a.evidence!=S::inferred&&a.evidence!=S::measured)return false;
    return a.direction==B::flat||a.direction==B::orb||a.direction==B::balanced;
}
constexpr RESULT reconcile(const MODEL& m) {
    using B=I::BIAS;using S=I::STATE;using T=I::STATUS;
    if(!valid(m.presentation)||!valid(m.proportions))return {B::unknown,T::hold};
    if(m.loss.available){
        if(!m.loss.metric_id||!m.loss.source_id)return {B::unknown,T::hold};
        const auto b=m.loss.flat<m.loss.orb?B::flat:m.loss.orb<m.loss.flat?B::orb:B::balanced;
        return {b,T::measured};
    }
    if(m.presentation.evidence==S::unknown||m.proportions.evidence==S::unknown)
        return {B::unknown,T::hold};
    return {m.presentation.direction==m.proportions.direction?
        m.presentation.direction:B::unknown,T::provisional};
}
}
constexpr bool verify() {
    using B=I::BIAS;using S=I::STATE;
    constexpr unsigned long long values[]={0,1,~0ULL};
    for(unsigned a=0;a<5;++a)for(unsigned b=0;b<4;++b)
    for(unsigned c=0;c<5;++c)for(unsigned d=0;d<4;++d)
    for(auto flat:values)for(auto orb:values)
    for(unsigned mask=0;mask<8;++mask){
        const POC::MODEL m{{static_cast<B>(a),static_cast<S>(b)},
            {static_cast<B>(c),static_cast<S>(d)},
            {flat,orb,mask&1u?1ULL:0ULL,mask&2u?1ULL:0ULL,(mask&4u)!=0}};
        const auto expected=POC::reconcile(m);
        const auto actual=SWE::INNOVATION(m.presentation,m.proportions,m.loss);
        if(actual.bias!=expected.bias||actual.status!=expected.status||
           actual.presentation.direction!=m.presentation.direction||
           actual.presentation.evidence!=m.presentation.evidence||
           actual.proportions.direction!=m.proportions.direction||
           actual.proportions.evidence!=m.proportions.evidence||
           actual.loss.flat!=flat||actual.loss.orb!=orb||
           actual.loss.metric_id!=m.loss.metric_id||
           actual.loss.source_id!=m.loss.source_id||
           actual.loss.available!=m.loss.available)return false;
    }
    return true;
}
static_assert(SWE::INNOVATION({I::BIAS::flat,I::STATE::inferred},
    {I::BIAS::orb,I::STATE::inferred}).status==I::STATUS::provisional);
int main(){return verify()?0:1;}
