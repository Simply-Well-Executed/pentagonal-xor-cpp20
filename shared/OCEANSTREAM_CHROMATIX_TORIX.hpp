/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CHROMATIX_TORIX_HPP
#define SWE_OCEANSTREAM_CHROMATIX_TORIX_HPP
namespace OCEANSTREAM::CHROMATIX_TORIX {
using U64=unsigned long long;
enum class STATE:unsigned char{HOLD,EMPTY,FLOW,BACKPRESSURE,CONFLICT};
struct HEAD{U64 photon{},source_receipt{},revision{},reservation{},credit_receipt{};unsigned pending{},aperture{},credit{},quantum{},push_request{};bool admitted{};};
struct PRISM{HEAD original{};unsigned offered{},retained{};STATE state{};};
constexpr unsigned MIN(unsigned a,unsigned b) noexcept{return a<b?a:b;}
constexpr PRISM TORIX(const HEAD& h) noexcept{
 PRISM p{h,0,h.pending,STATE::HOLD};
 if(!h.photon||!h.source_receipt||!h.revision||!h.reservation||!h.credit_receipt||!h.admitted)return p;
 if(!h.pending){p.state=STATE::EMPTY;return p;}
 p.offered=MIN(MIN(h.pending,h.aperture),MIN(h.credit,h.quantum));p.retained=h.pending-p.offered;
 p.state=p.offered?STATE::FLOW:STATE::BACKPRESSURE;return p;
}
constexpr bool PRISM_INTEGRITY(const PRISM& p) noexcept{const auto q=TORIX(p.original);return p.offered==q.offered&&p.retained==q.retained&&p.state==q.state;}
struct WITNESS{PRISM original{};unsigned accepted{},remaining{};STATE state{};};
constexpr WITNESS RECONCILE(const PRISM& p,unsigned accepted) noexcept{
 WITNESS w{p,0,p.original.pending,STATE::HOLD};
 if(!PRISM_INTEGRITY(p)||accepted>p.offered||(accepted&&p.state!=STATE::FLOW)){w.state=STATE::CONFLICT;return w;}
 if(p.state==STATE::HOLD)return w;
 w.accepted=accepted;w.remaining-=accepted;w.state=!w.remaining?STATE::EMPTY:accepted?STATE::FLOW:STATE::BACKPRESSURE;return w;
}
inline constexpr bool PAYLOAD_MODIFIED=false,COLOR_DEPENDENT=false,PUSH_REQUIRED=false,SIGNAL_AUTHORIZES_EXECUTION=false;
}
#endif
