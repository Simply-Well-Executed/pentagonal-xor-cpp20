/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_CONTINUITY_CUSTODY_HPP
#define SWE_CONTINUITY_CUSTODY_HPP
#include "BOND.hpp"
#include "OBSERVATION.hpp"
#include "nullrpc.hpp"
namespace swe::continuity_custody {
using U64=unsigned long long;
enum class STATE:unsigned char { HOLD, DISCONTINUITY, RESTORATION_FAILED, OBSERVATION_FAILED, CONTINUOUS };
enum class CHECK:unsigned char { UNOBSERVED, FAIL, PASS };
struct WITNESS {
    U64 previous_output{},next_input{},protocol{};
    bool present{};
    CHECK bidi{},pipi{};
};
constexpr STATE INSPECT(WITNESS w) noexcept {
    if(!w.present||!w.protocol||!w.previous_output||!w.next_input) return STATE::HOLD;
    if(BOND::ALARM(w.previous_output,w.next_input)) return STATE::DISCONTINUITY;
    if(w.bidi==CHECK::FAIL||w.pipi==CHECK::FAIL) return STATE::RESTORATION_FAILED;
    if(w.bidi!=CHECK::PASS||w.pipi!=CHECK::PASS) return STATE::HOLD;
    return STATE::CONTINUOUS;
}
// Aggregate receipts alone cannot establish individual lap identities.
struct AGGREGATE { ::OBSERVATION::RECEIPT source{}; bool present{}; STATE state{STATE::HOLD}; };
constexpr AGGREGATE OBSERVE(::OBSERVATION::RECEIPT r,bool present) noexcept {
    AGGREGATE w{r,present,STATE::HOLD};
    if(!present) return w;
    if(r.status==::OBSERVATION::STATUS::INVALID_OBSERVATION) {
        if(!r.bidi_restored_source||!r.pipi_restored_source) w.state=STATE::RESTORATION_FAILED;
        else w.state=STATE::OBSERVATION_FAILED;
        return w;
    }
    if(r.status==::OBSERVATION::STATUS::VALID_OBSERVATION &&
       r.requested==::OBSERVATION::VALIDATION_REPLAYS && r.completed==r.requested &&
       r.stable&&r.bidi_restored_source&&r.pipi_restored_source)
        w.state=STATE::HOLD; // aggregate success is not a per-lap BOND witness
    return w;
}
struct ORG final {};
struct INT final { static constexpr bool VERIFY() noexcept {
    constexpr CHECK p=CHECK::PASS,f=CHECK::FAIL,u=CHECK::UNOBSERVED;
    return INSPECT({})==STATE::HOLD &&
      INSPECT({1,2,9,true,p,p})==STATE::DISCONTINUITY &&
      INSPECT({1,1,9,true,f,u})==STATE::RESTORATION_FAILED &&
      INSPECT({1,1,9,true,p,u})==STATE::HOLD &&
      INSPECT({1,1,9,true,p,p})==STATE::CONTINUOUS &&
      INSPECT({1,1,9,true,static_cast<CHECK>(255),p})==STATE::HOLD &&
      OBSERVE({},false).state==STATE::HOLD &&
      OBSERVE({99999,99999,true,true,true,::OBSERVATION::STATUS::VALID_OBSERVATION},true).state==STATE::HOLD &&
      OBSERVE({9,9,true,true,true,::OBSERVATION::STATUS::TEST_OBSERVATION},true).state==STATE::HOLD;
} };
using LOCAL=SWE::nullRPC<ORG,WITNESS,INT>;
static_assert(LOCAL::VERIFY());
} // namespace swe::continuity_custody
#endif
