/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_ACCESSABLE_ADAPTIVE_GLONASS_HPP
#define SWE_OCEANSTREAM_ACCESSABLE_ADAPTIVE_GLONASS_HPP
#include "OCEANSTREAM_AIRGAP.hpp"
#include "GOLGEYE.hpp"
#include "MEMAGON.hpp"
namespace OCEANSTREAM::ACCESSABLE_ADAPTIVE_GLONASS {
namespace G=SWE::BIOLOGY::GOLGEYE;
namespace S=swe::computation_signal_custody;
// Legacy public facade. Only this adapter imports the biological custody graph.
// A successful projection is a review indication, never authentication.
constexpr SIGNAL_REVIEW PROJECT_SIGNAL(const G::WITNESS& signal) noexcept {
 const auto& source=signal.signal.signal.source.source;
 return {source.workload,source.protocol,source.receipt,signal.cell_record,
         signal.signal_record,G::INSPECT(signal)==G::STATE::REVIEWABLE};
}
template<unsigned N,unsigned M>constexpr HEAD_RECEIPT<N> HEAD(
 const P::PHOTON<N>& plan,const R::POOL<M>& pool,U64 reservation,
 const G::WITNESS& signal,U64 event_record,bool request_attestation) noexcept {
 return HEAD(plan,pool,reservation,PROJECT_SIGNAL(signal),event_record,request_attestation);
}
}
#endif
