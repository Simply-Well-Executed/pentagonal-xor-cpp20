# BIOFIZZ CROWN R03 | TALON R09 | SAPPHIRE CROWN55
SPDX-License-Identifier: 0BSD

RELEASE HOLD. User explicitly selected the theoretical equal-limb floor from BIOFIZZ CROWN R02. Starting PR #458 HEAD 43fd8d64cf8040e8223c6668ffb3c0b09623536f. R07 and R08 source and protocols frozen; no native R08 receipt supplied. New profile, not a revision of frozen wire data. Offline generic record codec only; no physical OT, aircraft, control or safety certification.

## Information bound and construction
For arbitrary 256-bit canonical input, any three equally sized byte limbs must distinguish 2^256 possible records. Three 10-byte limbs hold at most 240 bits, insufficient. Thus ceil(32/3)=11 bytes per limb and 55 total bytes is the minimum under fixed five equal whole-byte limbs, any three survivors, no external payload information used for decoding. This is not a universal minimum for bit-packed, variable-width, restricted-state or side-information coding. CROWN55 attains the bound using the same R02 generator [I3;1,1,1;1,2,4] in GF(256) with polynomial 0x11b. All ten three-row determinants remain nonzero; exact erasure recovery is independent of limb length.

| Limb | Inclusive byte offsets | Contents |
|---|---|---|
| A | 0..10 | 11 canonical bytes |
| B | 11..21 | 11 canonical bytes |
| C | 22..32 | 10 canonical bytes, 1 required zero pad |
| P | 33..43 | A XOR B XOR C |
| Q | 44..54 | A XOR 2B XOR 4C |

Native AMD64 arithmetic: one 8-byte packed field block and one 3-byte packed tail per limb; explicit byte loads/stores, no unaligned typed accesses, no reading past limb boundaries. Last padding octet checked after reconstruction. No in-band version, mask or identity; externally selected profile, authenticated availability and frame custody remain required. 55 bytes versus R08 60 (-5; 8.3333%) and R07 162 (-107; 66.04938%). These are serialized frame sizes, not system memory, energy or measured latency. CROWN60 remains a comparison candidate; alignment may favor it, so do not declare CROWN55 fastest.

## Evidence and implementation
New zero-include shared/BIOFIZZ_CROWN_R03.hpp, distinct include/NUTMEG_TALON_CROWN55.hpp and labs/MILLETSTONED/NUTMEG_TALON_R09_CORE.cpp. Existing five ALPINE gates, trusted external HEAD, exact MAESTRO successor, no application witness, no writes on HOLD/REJECTED, and scalar egress oracle retained. Separate CROWN55 encode/step/recover C exports. Strict 55-byte frame length; R08 60-byte frame rejected. No implicit conversion or bypass of gates. All 32 masks at codec and integration layers authored, plus 256 basis bits x ten exact-three survivor sets = 2560 authored constexpr cases, divided into per-byte assertions. All-ones, nonzero padding, malformed length/mask/permit, stale expected state, in-place dual-loss, contradictions retained. Model-only authoring verification: separate JS BigInt packed arithmetic translation with scalar parity oracle across 256 basis bits x 32 masks (8192 total; 4096 exact recoveries including healthy, 4096 HOLD), absent slots poisoned. This was not compilation/execution of repository C++, not independent external review and not a security proof; no JS product source or dependency added.

R09 collector retains native MSVC AMD64, /GS, /WX, /X, /O2, /Ob0 and finite constexpr budget, modular and generated zero-include monolith, 23 selected source pins and 3 expected exports. No link, native runtime, actual memory mapping, timing, aggregate 4 GiB admission, durable recovery or physical fault-domain qualification. For OCTANE compare CROWN55 and CROWN60 under identical approved native runtime protocol, including all ten two-erasure cases; measure latency, throughput and energy separately. No performance claims from byte count. No new network, workflows or CMake changes. RELEASE HOLD.
