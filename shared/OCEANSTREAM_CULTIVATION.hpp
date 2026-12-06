/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CULTIVATION_HPP
#define SWE_OCEANSTREAM_CULTIVATION_HPP

namespace OCEANSTREAM {

    constexpr unsigned BATCH_WIDTH = 7u;

    enum class CULTIVATION_STATE : unsigned char {
        UNINSPECTED,
        UNKNOWN,
        BLOCKED,
        RESOLVED
    };

    struct CULTIVATION {
        CULTIVATION_STATE moss[BATCH_WIDTH]{};

        constexpr bool mapped() const noexcept {
            for (unsigned i = 0; i < BATCH_WIDTH; ++i) {
                if (moss[i] ==
                    CULTIVATION_STATE::UNINSPECTED)
                    return false;
            }

            return true;
        }

        // A cultivation gate only; not dispatch authorization.
        constexpr bool eligible(
            unsigned stone
        ) const noexcept {
            return stone < BATCH_WIDTH
                && mapped()
                && moss[stone] ==
                    CULTIVATION_STATE::RESOLVED;
        }
    };

    constexpr bool cultivation_fixture() noexcept {
        CULTIVATION c{};
        if (c.mapped() || c.eligible(0u)) return false;
        for (unsigned i = 0; i < BATCH_WIDTH; ++i)
            c.moss[i] = CULTIVATION_STATE::RESOLVED;
        if (!c.mapped() || c.eligible(BATCH_WIDTH)) return false;
        for (unsigned i = 0; i < BATCH_WIDTH; ++i)
            if (!c.eligible(i)) return false;
        c.moss[1] = CULTIVATION_STATE::UNKNOWN;
        if (!c.mapped() || c.eligible(1u) || !c.eligible(0u))
            return false;
        c.moss[1] = CULTIVATION_STATE::BLOCKED;
        if (!c.mapped() || c.eligible(1u)) return false;
        c.moss[6] = CULTIVATION_STATE::UNINSPECTED;
        return !c.mapped() && !c.eligible(0u);
    }

    static_assert(cultivation_fixture());

}

#endif
