/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_LOIAG_CUSTODY_HPP
#define SWE_LOIAG_CUSTODY_HPP
#include "COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL.hpp"
#include "work_custody.hpp"
#include "dektana_custody.hpp"
#include "atomic_bond_custody.hpp"
#include "integrity_entropy.hpp"
namespace swe::loiag_custody {
namespace E=SWE::EDUCATION;
namespace O=swe::optimization_custody;
namespace W=swe::work_custody;
namespace D=swe::dektana_custody;
namespace C=swe::conformance_custody;
namespace B=swe::continuity_custody;
namespace A=swe::atomic_bond_custody;
struct WITNESS {
    E::LOIAG source{};
    bool present{};
    D::KEY key{};
    O::WITNESS optimization{};
    B::WITNESS continuity{};
    A::FINGERPRINT fingerprint{};
    A::ACORN shell{};
    swe::alonz::Witness alonz{};
};
constexpr O::STATE INSPECT(const WITNESS& w) noexcept {
    if(!w.present||!D::VALID(w.key)) return O::STATE::HOLD;
    const auto f=O::FOLD(w.optimization);
    const auto b=B::INSPECT(w.continuity);
    if(f==O::STATE::FAIL||b==B::STATE::DISCONTINUITY||b==B::STATE::RESTORATION_FAILED)
        return O::STATE::FAIL;
    if(w.source.provenance.status==E::STATUS::FAIL||
       w.source.coverage.status==E::STATUS::FAIL||
       w.source.qualification.status==E::STATUS::FAIL) return O::STATE::FAIL;
    if(f!=O::STATE::PASS||b!=B::STATE::CONTINUOUS||
       w.continuity.protocol!=w.key.scope||
       !E::VERIFIED(w.source.provenance)||!E::VERIFIED(w.source.coverage)||
       !E::VERIFIED(w.source.qualification)) return O::STATE::HOLD;
    if(!A::VALID(w.fingerprint)) return O::STATE::HOLD;
    const auto& c=w.fingerprint.continuity;
    if(c.previous_output!=w.continuity.previous_output||c.next_input!=w.continuity.next_input||
       c.protocol!=w.continuity.protocol||c.present!=w.continuity.present||
       c.bidi!=w.continuity.bidi||c.pipi!=w.continuity.pipi) return O::STATE::FAIL;
    const auto envelope=A::ALONZ(w.fingerprint,w.shell,w.alonz);
    if(envelope==swe::alonz::Verdict::Reject) return O::STATE::FAIL;
    if(envelope!=swe::alonz::Verdict::Accept) return O::STATE::HOLD;
    const auto work=W::CLASSIFY({w.source.original_reviews,w.source.consolidated_reviews,true});
    if(work==W::STATE::UNDEFINED) return O::STATE::HOLD;
    return work==W::STATE::REDUCED&&E::EFFICIENT(w.source)?O::STATE::PASS:O::STATE::FAIL;
}
constexpr auto OBSERVE(WITNESS w,C::OUTCOME expected,bool protocol_matched) noexcept {
    return swe::conformance_observer::BIND(w,INSPECT(w),expected,protocol_matched);
}
// Qualification is separate from a conformance pass on an expected fault.
constexpr D::RECEIPT RECEIPT(WITNESS w,C::OUTCOME expected,bool protocol_matched) noexcept {
    const auto result=OBSERVE(w,expected,protocol_matched);
    return {w.key,D::DOMAIN::DUPLICATION,w.present,true,
        {w.optimization.clean,result.classification},result.conformance};
}
constexpr WITNESS FIXTURE() noexcept {
    constexpr E::EVIDENCE p{E::STATUS::PASS,"synthetic"};
    constexpr auto fingerprint=A::FIXTURE();
    return {{6,3,p,p,p},true,{1,2,3,4,true},{O::STATE::PASS,O::STATE::PASS},
        fingerprint.continuity,fingerprint,A::ENCODE(fingerprint),
        {swe::alonz::JigEvidence::IndependentlyVerified,true}};
}
constexpr bool VERIFY() noexcept {
    auto w=FIXTURE();
    if(INSPECT(w)!=O::STATE::PASS||INSPECT({})!=O::STATE::HOLD) return false;
    w.source.consolidated_reviews=0;
    if(INSPECT(w)!=O::STATE::FAIL||OBSERVE(w,C::OUTCOME::FAULT,true).state()!=C::STATE::PASS) return false;
    auto r=RECEIPT(w,C::OUTCOME::FAULT,true);
    if(O::FOLD(r.optimization)!=O::STATE::FAIL) return false;
    w=FIXTURE();w.continuity.next_input=2;
    if(INSPECT(w)!=O::STATE::FAIL) return false;
    w=FIXTURE();w.fingerprint.present=false;
    if(INSPECT(w)!=O::STATE::HOLD) return false;
    w=FIXTURE();w.shell.bytes[1]^=1;
    if(INSPECT(w)!=O::STATE::FAIL) return false;
    w=FIXTURE();w.alonz={};
    if(INSPECT(w)!=O::STATE::HOLD) return false;
    w=FIXTURE();w.source.coverage={};
    if(INSPECT(w)!=O::STATE::HOLD) return false;
    w=FIXTURE();w.optimization.clean=O::STATE::HOLD;
    return INSPECT(w)==O::STATE::HOLD;
}
// Independent aggregate integrity; local LOIAG qualification is unchanged.
constexpr auto INTEGRITY(const WITNESS& source,const swe::integrity::WITNESS& w) noexcept {
    auto evidence=w;
    evidence.scope_verified=evidence.scope_verified&&D::MATCH(source.key,w.observation_key)&&
        source.fingerprint.present&&source.fingerprint.identity.sequence==w.receipt&&
        INSPECT(source)==O::STATE::PASS;
    return swe::integrity_entropy::OBSERVE(evidence);
}
struct ORG final {};
struct INT final { static constexpr bool VERIFY() noexcept {return swe::loiag_custody::VERIFY();} };
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::loiag_custody
#endif
