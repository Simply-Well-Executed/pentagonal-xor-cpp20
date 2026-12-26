/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
// Copyright (c) 2026 Paul Allen Cheek
// Standalone native bytewise XOR throughput CLI; NOT the parity CLI.
// Zero C/C++ standard-library headers or calls. System APIs are explicit.
#include "pentagonal_xor.hpp"
#include "pxor_coreao_r01.hpp"

namespace {
constexpr pxor::usize default_payload = 16u * 1024u * 1024u;
constexpr pxor::usize max_payload = 256u * 1024u * 1024u;
static pxor::FixedBuffer<pxor::u8, default_payload> fixed_payload{};
}

#include "WATCHGUARD.hpp"
static int watchguard_operation(int argc, char** argv) {
    pxor::usize bytes = default_payload;
    bool strict_affinity = false;
    bool coreao = false;
    if (argc >= 2) {
        if (argc < 3 || argc > 5 ||
            !pxor::equals_cstr(argv[1], "--bytes")) {
            pxor::write_literal(
                "Usage: pentagonal_xor_cli [--bytes 0..268435456 [--strict-affinity] [--coreao]]\n",
                true);
            return 2;
        }
        if (!pxor::parse_decimal_limit(argv[2], max_payload, bytes)) {
            pxor::write_literal("Invalid byte count or option\n", true);
            return 2;
        }
        for (int i = 3; i < argc; ++i) {
            if (!strict_affinity && pxor::equals_cstr(argv[i], "--strict-affinity"))
                strict_affinity = true;
            else if (!coreao && pxor::equals_cstr(argv[i], "--coreao"))
                coreao = true;
            else {
                pxor::write_literal("Invalid or duplicate option\n", true);
                return 2;
            }
        }
    }

    // Request before first explicit payload write. Neither is a guarantee.
    const bool priority_raised = pxor::request_moderate_priority();
    const pxor::CorePinResult core = pxor::pin_to_active_core();
    if (strict_affinity && !core.pinned) {
        pxor::write_literal("Affinity pin rejected or unsupported\n", true);
        return 3;
    }

    constexpr pxor::ObfuscatedData label("IDKFA - PENTAGONAL XOR ENGINE", 42);
    constexpr pxor::u8 tag = pxor::EngineAuditor::first_cipher_byte(label);
    label.with_decrypted([&](pxor::StringSlice text) {
        pxor::write_literal("Header : ");
        pxor::write_raw(text.data(), text.size());
        pxor::write_literal(" [Tag: 0x");
        pxor::write_hex_byte(tag);
        pxor::write_literal("]\n");
    });

    // Fixed static storage at 16 MiB or less. Larger requests use native
    // OS pages rather than C++ new, malloc or the standard-library allocator.
    pxor::u8* mapped = nullptr;
    pxor::u8* storage = fixed_payload.data();
    if (bytes > fixed_payload.size()) {
        mapped = pxor::allocate_pages(bytes);
        if (!mapped) {
            pxor::write_literal("Native page allocation failed\n", true);
            return 4;
        }
        storage = mapped;
    }
    for (pxor::usize i = 0; i < bytes; ++i) storage[i] = 0x5A;

    const auto first = SWE::WATCHGUARD_COUNTER();
    if (coreao) pxor::coreao_r01::transform(storage, bytes);
    else pxor::fast_xor_buffer(pxor::ByteSlice{storage, bytes});
    const auto last = SWE::WATCHGUARD_COUNTER();

    // Scalar expected-output check outside timed interval.
    if (coreao && !pxor::coreao_r01::verify_filled(storage, bytes, 0x5A)) {
        pxor::write_literal("COREAO byte verification failed\n", true);
        pxor::release_pages(mapped, bytes);
        return 5;
    }

    // Read-only borrowed view, not OS-shared memory or thread synchronization.
    const pxor::ConstByteSlice observed{storage, bytes};
    pxor::u64 witness = 0;
    for (pxor::usize i = 0; i < observed.size(); ++i) {
        witness = witness * 131u + observed[i];
    }

    pxor::write_literal("Core   : ");
    if (core.pinned) pxor::write_u64(core.core_id);
    else pxor::write_literal("unpinned");
    pxor::write_literal("\nPriority : ");
    if (priority_raised) pxor::write_literal("moderately elevated");
    else pxor::write_literal("unchanged");
    pxor::write_literal("\nMode   : periodic 256-byte LUT (not exact seeded stream)\n");
    if (coreao) pxor::write_literal("COREAO : R01 five-lane candidate; byte verification passed\n");
    pxor::write_literal("Bytes  : ");
    pxor::write_u64(static_cast<pxor::u64>(bytes));
    pxor::write_literal("\nStorage: ");
    if (mapped) pxor::write_literal("native OS pages");
    else pxor::write_literal("fixed static buffer");
    pxor::write_literal("\nCPU cycles: ");
    if (SWE::WATCHGUARD::VALID(first,last)) pxor::write_u64(last.cycles-first.cycles);
    else pxor::write_literal("unavailable");
    pxor::write_literal("\nWitness: ");
    pxor::write_u64(witness);
    pxor::write_literal("\n");

    pxor::release_pages(mapped, bytes);
    return SWE::WATCHGUARD::VALID(first,last) ? 0 : 125;
}

int main(int argc, char** argv) {
#if defined(SWE_UNTRUSTED_TRIAL)
    return SWE::UNTRUSTED(SWE::WATCHGUARD_MAIN(watchguard_operation,argc,argv));
#else
    return SWE::WATCHGUARD_MAIN(watchguard_operation,argc,argv);
#endif
}
