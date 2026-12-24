/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_COREAO_R25.hpp"
// Educational record classification only. No reconstruction or physical system.
namespace SWE::DONBASS::BUF33::MAXIMUM_RESILIENCY_R30 {
namespace C=COREAO_R25;
namespace V=C::V;
enum class STATE:unsigned { COMPLETE, LOCALITY_ELIGIBLE, LOCALITY_FAIL, O_LIMIT };
struct REPORT {
 C::REPORT historical{};
 unsigned fail_mask[5]{},unknown_mask[5]{};
 unsigned complete_vistas{};
 STATE state{STATE::LOCALITY_FAIL};
};
// R25 remains frozen. R30 changes the proposed locality criterion from
// individual unavailable witnesses to distinct affected VISTAs.
// Eligibility is NOT recovered information, qualified operation or release.
constexpr bool evaluate(const C::COREAO& in,const C::BUDGET& budget,REPORT& out) noexcept {
 REPORT r{};
 if(!C::evaluate(in,budget,r.historical))return false;
 for(unsigned i=0;i<5;++i){
  for(unsigned k=0;k<5;++k){
   const auto s=in.witness[i*5+k].state;
   if(s==V::STATUS::FAIL)r.fail_mask[i]|=1u<<k;
   else if(s==V::STATUS::UNKNOWN)r.unknown_mask[i]|=1u<<k;
  }
  if(!(r.fail_mask[i]|r.unknown_mask[i]))++r.complete_vistas;
 }
 if(budget.stopped())r.state=STATE::O_LIMIT;
 else if(r.historical.affected_vistas>2)r.state=STATE::LOCALITY_FAIL;
 else if(!r.historical.affected_vistas)r.state=STATE::COMPLETE;
 else r.state=STATE::LOCALITY_ELIGIBLE;
 out=r;return true;
}
inline constexpr bool EQUAL_PRECISION_PROVEN=false,RECOVERY_PROVEN=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
