# TALON-R04 | SUPINE bus, ALPINE gates, five-gated prism
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User correction: do not orient the bus ALPINE; keep it SUPINE, and orient the gates ALPINE. User describes crossed shoelaces and folded bunny-ear knot, then rotating the football into a five-gated prism. R03's inclusive endpoints are preserved historically, not the current gate semantics. Starting HEAD 6c2c443da6239dac38c6c911b01405cd72ed1d69. No new run receipt.

## New explicit wire contract
TALON base remains 32 bytes. Version 4 SUPINE bus is four LE64 numeric words, each represented as two LE32 limbs (low then high): identity, generation, tick, packed geometry. Geometry retains R02 bit positions, version changes to 4. Gate view is the same four words in BE64; geometry version byte at gate offset 24, bus offset 31. Four pairs of limbs cross through the existing CHORUS butterfly independently per word; inverse restores exact bytes. Never reverse the whole record or change field order. No additional persistent state. Four application offsets remain LE32 after the base (48-byte example). Bus orientation means serialized data layout, not a physical hardware bus, ISA or text direction.

Example identity 0x0123456789ABCDEF: SUPINE EF CD AB 89 67 45 23 01; ALPINE 01 23 45 67 89 AB CD EF. A caller-held independently trusted ALPINE gate is required; merely deriving a gate view from an untrusted bus is not authentication. Legacy version-2 BE64 base is translated explicitly through nutmeg_supine_bus; old APIs including R03 endpoint functions and R02 checkpoint functions remain legacy, not version-4 interfaces. No new checkpoint format or durable recovery is implemented. No silent reinterpretation.

## Rotated football / pentagonal prism
Engineering interpretation: five logical ALPINE gates around one SUPINE data path, not five independent buses or five new hardware components.
1 HEAD: validate independently expected gate against bus state.
2 CROSS_IN: fold four word-local lace pairs; independent byte-position oracle checks conversion and exact expected bytes.
3 KERNEL: existing TALON bounded BASE_TICK or FLUTTER, requiring explicit permit; uses an ALPINE gate view and private legacy scratch for compatibility. No base-only application witness.
4 CROSS_OUT: inverse butterfly, exact byte-position and decoded-state round trip.
5 MAESTRO: independently construct expected next tick with same region and compare terminal gate; preserve application offsets; publish only on canonical PENTAGONAL_XAND PASS.
Missing permit or saturated tick yields HOLD; malformed/contradictory observations reject. Early failures stop the route, not presumed verified. Every accepted step performs five checks, with no autonomous motion. Rotation is a diagram/view, not a change to gate identity, order, authority or wire data. No persistent witness vector, no cryptographic protection, no concurrency or crash atomicity; caller owns trusted expected state, accessible buffers and exclusive publication. No direct memory mapping, actual scheduler or N+1 execution established.

## Qualification
New NUTMEG_TALON_LACE.hpp and NUTMEG_TALON_PRISM.hpp, R04 adapter and R04 collector. Nineteen exports including nutmeg_supine_bus (legacy32->v4 bus32), nutmeg_alpine_gate (bus32->gate32), nutmeg_prism_step (expected gate32 + bus32/48 -> successor bus32/48). Sixteen historical exports retained for historical formats only. Twenty-one selected source pins; independent LR32, LRTRL4326 and true RTL64 guarded profiles. Authored fixtures include explicit known byte vector, cross/inverse, wrong representation, tampered input, stale state, no output on failure, four ticks, overlap and app offset preservation. No compiler invocation or native execution in authoring; no claims of fixture passage. R01/R02/R03 and ANENA-R02 exact runs remain outstanding. Native MSVC production, 0BSD, stack protection, aggregate 4GiB, LOT41/BUILD-01, true big-endian target checks, link/runtime and release gates unchanged. RELEASE HOLD.
