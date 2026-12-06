/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_STREAM_BUFFER_HPP
#define SWE_OCEANSTREAM_STREAM_BUFFER_HPP
#include "OCEANSTREAM_STREAM_JSON.hpp"
namespace OCEANSTREAM::STREAM_BUFFER {
namespace C=STREAM_COUNTER;
template<class DESTINATION>struct BUFFER{
 DESTINATION& destination;char* storage{};unsigned capacity{},used{};C::COUNTER emitted{};bool valid{true};
 constexpr bool FLUSH() noexcept{if(!valid||used>capacity||(!storage&&used)){valid=false;return false;}if(!used)return true;auto candidate=emitted;if(!candidate.ADD(used)||!destination.WRITE(storage,used)){valid=false;return false;}emitted=candidate;used=0;return true;}
 constexpr bool PUT(char c) noexcept{if(!valid||!storage||!capacity||used>=capacity){valid=false;return false;}storage[used++]=c;return used!=capacity||FLUSH();}
 constexpr bool FINISH() noexcept{return FLUSH();}
};
// WRITE must be all-or-failure into a provisional destination. On any failure,
// abort externally; no automatic retry, publication, or partial-write claim.
}
#endif
