/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_STREAM_PHOTON_HPP
#define SWE_OCEANSTREAM_STREAM_PHOTON_HPP
#include "OCEANSTREAM_STREAM_COUNTER.hpp"
#include "OCEANSTREAM_GOLGEYE_RESERVATION.hpp"
namespace OCEANSTREAM::STREAM_PHOTON {
namespace C=STREAM_COUNTER;namespace R=GOLGEYE_RESERVATION;using U64=unsigned long long;
enum class WING:unsigned char{THAILONGA,THAINLONGA};
enum class STATE:unsigned char{HOLD,PREVIEW,CONFLICT};
struct SIGNAL{U64 identity{},island{},workload{},protocol{},revision{},source_receipt{},resource_receipt{},pool_generation{};WING wing{};C::COUNTER measured{};unsigned staging_bytes{},bus_width{};STATE state{};};
constexpr bool VALID_BUS(unsigned w) noexcept{return w==1||w==2||w==4||w==8;}
constexpr bool VALID(const SIGNAL& s) noexcept{return s.identity&&s.island&&s.workload&&s.protocol&&s.revision&&s.source_receipt&&s.resource_receipt&&s.pool_generation&&s.measured.WIDTH()&&VALID_BUS(s.bus_width)&&(s.wing==WING::THAILONGA||s.wing==WING::THAINLONGA);}
constexpr SIGNAL PREPARE(SIGNAL s,unsigned preferred,unsigned available) noexcept{s.state=STATE::HOLD;s.staging_bytes=0;if(!VALID(s)||!preferred||!available)return s;s.staging_bytes=preferred<available?preferred:available;s.state=STATE::PREVIEW;return s;}
struct PROPOSAL{bool valid{};R::REQUEST request{};};
constexpr PROPOSAL REQUEST(const SIGNAL& s) noexcept{if(!VALID(s)||s.state!=STATE::PREVIEW||!s.staging_bytes)return {};R::REQUEST r{s.identity,s.island,s.workload,s.protocol,s.revision,s.resource_receipt,s.pool_generation,{s.staging_bytes,0,1}};return {R::VALID(r),r};}
// Payload-only reservation: caller separately accounts for all metadata and workspace.
inline constexpr bool SIGNAL_AUTHORIZES_EXECUTION=false;
}
#endif
