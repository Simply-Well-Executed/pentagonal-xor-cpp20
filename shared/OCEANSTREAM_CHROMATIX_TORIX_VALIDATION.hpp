/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CHROMATIX_TORIX_VALIDATION_HPP
#define SWE_OCEANSTREAM_CHROMATIX_TORIX_VALIDATION_HPP
#include "OCEANSTREAM_CHROMATIX_TORIX.hpp"
namespace OCEANSTREAM::CHROMATIX_TORIX::VALIDATION {
constexpr HEAD BASE() noexcept{return {1,1,1,1,1,12,8,5,8,0,true};}
constexpr bool RETENTION() noexcept{auto p=TORIX(BASE());auto w=RECONCILE(p,3);return p.offered==5&&p.retained==7&&w.remaining==9;}
constexpr bool PERMEABILITY() noexcept{auto h=BASE();h.credit=h.aperture=h.quantum=12;return TORIX(h).offered==12;}
constexpr bool CONSTRICTION() noexcept{for(unsigned a=0;a<5;++a)for(unsigned b=0;b<5;++b)for(unsigned c=0;c<5;++c)for(unsigned d=0;d<5;++d){auto h=BASE();h.pending=a;h.aperture=b;h.credit=c;h.quantum=d;unsigned expected=0;for(unsigned n=0;n<5;++n)if(n<=a&&n<=b&&n<=c&&n<=d)expected=n;auto p=TORIX(h);if(p.offered!=expected||p.retained!=a-expected)return false;}return true;}
constexpr bool CLOGGING() noexcept{auto h=BASE();h.credit=0;auto p=TORIX(h);return p.state==STATE::BACKPRESSURE&&RECONCILE(p,0).remaining==12;}
constexpr bool NILQUOTIENT() noexcept{auto h=BASE();auto a=TORIX(h);h.push_request=~0u;return TORIX(h).offered==a.offered&&a.offered==5;}
constexpr bool CONSERVATION() noexcept{auto p=TORIX(BASE());for(unsigned n=0;n<=p.offered;++n){auto w=RECONCILE(p,n);if(w.state==STATE::CONFLICT||w.accepted+w.remaining!=12)return false;}if(RECONCILE(p,6).state!=STATE::CONFLICT)return false;p.offered=12;p.retained=0;return RECONCILE(p,12).state==STATE::CONFLICT;}
static_assert(RETENTION());static_assert(PERMEABILITY());static_assert(CONSTRICTION());static_assert(CLOGGING());static_assert(NILQUOTIENT());static_assert(CONSERVATION());
// Dynamic stability, actual byte neutrality and feedback are in DREAM_BYLIGHT_VALIDATION.
}
#endif
