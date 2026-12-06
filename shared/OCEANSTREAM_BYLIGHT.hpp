/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_BYLIGHT_HPP
#define SWE_OCEANSTREAM_BYLIGHT_HPP
#include "NETWORK_PRIME.hpp"
#include "OCEANSTREAM_CHROMATIX_TORIX.hpp"
namespace OCEANSTREAM::BYLIGHT {
namespace N=SWE::NETWORK_PRIME;using U64=unsigned long long;
enum class STATE:unsigned char{HOLD,REVIEWABLE,CONTRADICTION};
struct SOURCE{U64 revision{},source_receipt{},protocol{},epoch{},offset{};unsigned raw{},light{};};
struct WITNESS{SOURCE original{};N::MPEG_LAB::RECEIPT tx{};unsigned raw{},restored{},pair_ordinal{};bool scratch_restored{};STATE state{};};
constexpr WITNESS OBSERVE(const SOURCE& s) noexcept{
 WITNESS w{};w.original=s;if(!s.revision||!s.source_receipt||!s.protocol||!s.epoch||s.raw>=256||s.light>=256)return w;
 w.raw=N::VISTA::WORD(s.raw,0);w.tx=N::MPEG_LAB::TX(w.raw,s.light,s.epoch);w.restored=N::MPEG_LAB::RX(w.tx,s.epoch);w.scratch_restored=N::MPEG_LAB::UNCOMPUTE(w.tx,s.epoch);w.pair_ordinal=256u*s.raw+s.light;
 w.state=w.raw==s.raw&&w.restored==s.raw&&w.scratch_restored?STATE::REVIEWABLE:STATE::CONTRADICTION;return w;
}
// Decode actual received encoded byte, not a regenerated TX receipt.
// This reversible permutation is not authentication or MPEG conformance.
constexpr unsigned RX_WORD(unsigned encoded,unsigned light) noexcept{
 if(encoded>=256||light>=256)return 256;
 const auto f=N::VISTA::WORD(encoded,4);const auto s=N::DUTCH_FOLD::SEAL(f,true);
 return N::SYMBOL_PRIME::TRANSFORM(s,N::SYMBOL_PRIME::INVERSE(N::SYMBOL_PRIME::CHAOS))^light;
}
inline constexpr bool MPEG_CONFORMANCE=false,SOURCE_AUTHENTICATION=false,RELEASE_AUTHORIZED=false;
}
#endif
