/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
// Copyright (c) 2026 Paul Allen Cheek
// Standalone native bytewise XOR throughput CLI; NOT the parity CLI.
// Zero C/C++ standard-library headers or calls. System APIs are explicit.
#include "main.h"
#include "main.hpp"

#if defined(SWE_CHESTER_R03) && defined(SWE_CHESTER_FASTPI_R01_CONTROL)
#error Conflicting CHESTER qualification profiles
#endif

namespace {
using namespace pxor::chester;
// New FASTPI key must match every canonical periodic XOR key byte.
static_assert([]() constexpr {
    for(pxor::usize i=0;i<fastpi::period;++i)
        if(fastpi::key[i]!=pxor::PENTAGONAL_LUT[i]) return false;
    return true;
}(),"FASTPI periodic key compatibility");
static pxor::FixedBuffer<pxor::u8, default_payload> fixed_payload{};

template<bool Fast>
int watchguard_run(const Options& options) {
    const pxor::usize bytes=options.bytes;
    const bool coreao=options.coreao;
    [[maybe_unused]] bool priority_raised=false;
    [[maybe_unused]] pxor::CorePinResult core{};
    if constexpr (!Fast) {
        priority_raised=pxor::request_moderate_priority();
        core=pxor::pin_to_active_core();
        if(options.strict_affinity && !core.pinned) {
            pxor::write_literal("Affinity pin rejected or unsupported\n",true);
            return 3;
        }
    }

    Reporter<Fast> report{};
    constexpr pxor::ObfuscatedData label("IDKFA - PENTAGONAL XOR ENGINE",42);
    constexpr pxor::u8 tag=pxor::EngineAuditor::first_cipher_byte(label);
    label.with_decrypted([&](pxor::StringSlice text) {
        report.literal("Header : ");
        report.raw(text.data(),text.size());
        report.literal(" [Tag: 0x");
        report.hex(tag);
        report.literal("]\n");
    });

    // OS page ownership remains authoritative; FASTPI does not fake allocation.
    pxor::u8* mapped=nullptr;
    pxor::u8* storage=fixed_payload.data();
    if(bytes>fixed_payload.size()) {
        mapped=pxor::allocate_pages(bytes);
        if(!mapped) {
            pxor::write_literal("Native page allocation failed\n",true);
            return 4;
        }
        storage=mapped;
    }
    for(pxor::usize i=0;i<bytes;++i) storage[i]=0x5A;

    const auto first=SWE::WATCHGUARD_COUNTER();
    if(coreao) {
#if defined(SWE_CHESTER_FASTPI_R01_CONTROL)
        pxor::coreao_r01::transform(storage,bytes);
#else
        if constexpr (Fast) fastpi::transform(storage,bytes);
        else pxor::coreao_r01::transform(storage,bytes);
#endif
    } else pxor::fast_xor_buffer(pxor::ByteSlice{storage,bytes});
    const auto last=SWE::WATCHGUARD_COUNTER();
    const bool counter_valid=SWE::WATCHGUARD::VALID(first,last);

    // Same witness and transform timing boundary in both policies.
    pxor::u64 witness=0;
    bool bytes_valid=true;
    if constexpr (Fast) {
#if defined(SWE_CHESTER_FASTPI_R01_CONTROL)
        const auto observation=observe(storage,bytes,0x5A);
#else
#if defined(SWE_CHESTER_R03)
        const auto observation=fastpi::r03::observe(storage,bytes,0x5A);
#else
        const auto observation=fastpi::observe(storage,bytes,0x5A);
#endif
#endif
        witness=observation.witness;
        bytes_valid=observation.valid;
    } else {
        if(coreao) bytes_valid=pxor::coreao_r01::verify_filled(storage,bytes,0x5A);
        const pxor::ConstByteSlice observed{storage,bytes};
        if(bytes_valid)
            for(pxor::usize i=0;i<observed.size();++i)
                witness=witness*131u+observed[i];
    }
    if(!bytes_valid) {
        pxor::write_literal("COREAO byte verification failed\n",true);
        pxor::release_pages(mapped,bytes);
        return 5;
    }

    report.literal("Core   : ");
    if constexpr (Fast) report.literal("not requested (FASTPI)");
    else if(core.pinned) report.number(core.core_id);
    else report.literal("unpinned");
    report.literal("\nPriority : ");
    if constexpr (Fast) report.literal("not requested (FASTPI)");
    else if(priority_raised) report.literal("moderately elevated");
    else report.literal("unchanged");
    report.literal("\nMode   : periodic 256-byte LUT (not exact seeded stream)\n");
    if(coreao) {
#if defined(SWE_CHESTER_FASTPI_R01_CONTROL)
        report.literal("COREAO : R01 five-lane candidate; byte verification passed\n");
#else
        if constexpr (Fast) report.literal("COREAO : R02 paired-direction candidate; byte verification passed\n");
        else report.literal("COREAO : R01 five-lane candidate; byte verification passed\n");
#endif
    }
    if constexpr (Fast) {
        report.literal("Policy : FASTPI\n");
#if defined(SWE_CHESTER_R03)
        report.literal("Observer : R03 four-chain FLYWHEEL\n");
#endif
    }
    report.literal("Bytes  : ");
    report.number(static_cast<pxor::u64>(bytes));
    report.literal("\nStorage: ");
    if(mapped) report.literal("native OS pages");
    else report.literal("fixed static buffer");
    report.literal("\nCPU cycles: ");
    if(counter_valid) report.number(last.cycles-first.cycles);
    else report.literal("unavailable");
    report.literal("\nWitness: ");
    report.number(witness);
    report.literal("\n");

    // SHORTESTPI admission is defined only in the companion main.hpp.
    const bool admit=!Fast || shortestpi::admit_current(true,storage!=nullptr && bytes<=max_payload,
                                            bytes_valid,counter_valid,report.good());
    pxor::release_pages(mapped,bytes);
    if(!admit) {
        pxor::write_literal("FASTPI report admission failed\n",true);
        return counter_valid?6:125;
    }
    if(!report.finish()) {
        pxor::write_literal("FASTPI output failed\n",true);
        return 6;
    }
    return counter_valid?0:125;
}

int watchguard_operation(int argc,char** argv) {
    Options options{};
    if(!parse(argc,argv,options)) {
        pxor::write_literal("Usage: pentagonal_xor_cli [--bytes 0..268435456 [--coreao] [--statpi|--fastpi] [--strict-affinity]]; strict affinity requires STATPI; FASTPI-only build rejects STATPI\n",true);
        return 2;
    }
#if defined(SWE_CHESTER_FASTPI_ONLY)
    return watchguard_run<true>(options);
#else
    return options.mode==policy::FASTPI ? watchguard_run<true>(options)
                                        : watchguard_run<false>(options);
#endif
}
} // namespace

int main(int argc, char** argv) {
#if defined(SWE_UNTRUSTED_TRIAL)
    return SWE::UNTRUSTED(SWE::WATCHGUARD_MAIN(watchguard_operation,argc,argv));
#else
    return SWE::WATCHGUARD_MAIN(watchguard_operation,argc,argv);
#endif
}
