/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE {
    // Local interface contract only; not an OS sandbox or binary audit.
    template<class ORG, class IMP, class INT>
    struct nullRPC final {
        using reORG=ORG;
        using reIMP=IMP;
        using reINT=INT;
        static constexpr bool REMOTE_CALLS=false;
        static constexpr bool NETWORK=false;
        static constexpr bool VERIFY() noexcept {
            return reINT::VERIFY();
        }
        template<class... Args>
        static void REMOTE(Args&&...)=delete;
    };
}
