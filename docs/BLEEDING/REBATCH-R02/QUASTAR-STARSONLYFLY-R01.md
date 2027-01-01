<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# STARSONLYFLY R01 | HYPERNION | MATH × BIOFIZZ

Entry PR #703 HEAD 5d67c46dd676087fd761a01d577318a008db589f, branch bleeding/universal-bleed-r01. User explicitly names the preceding five-component fusion STARSONLYFLY and requests HYPERNION. New additive LAB specialization, not a rename or redefinition of historical HYPERNION projects or FLEC's local MIDI vocabulary. No existing module or denominator mutated.

Source authority at entry: MATH SAMPLESTAR c69c63c2eab33691a315ba58ed13f066766e7677; SAMPLESTAR f85f6f1422ab177bc3e1fec30bdab876b2be739c; SOUNDSTAR FM-PSK 6a002526098bd736f8df3c44678de155c191ba76; MATH SOUND 5b78ddf2ea93f78d4b49709397a324059cc7c8da; SOUND 5ee3313a6335b5fda14e6700ee5ab577aa28dc42; MATH CRYPTOSTAR 522e361b00dbb83df109cabea1f3e0f7514116d4; CRYPTOSTAR 52528ebac1f829dedce7b3ca24138be71d3173db; RSA4096 CNG provider candidate 683b393d5337e0ca2c9bf87e0ea5d7f8416b1394 (separate, not imported).

| Artifact | Actual Git blob |
|---|---|
| [shared/BIOFIZZ_MATH_STARSONLYFLY_R01.hpp](../../../shared/BIOFIZZ_MATH_STARSONLYFLY_R01.hpp) | 35c864b5ba25b0eb746565f105ae0b14df5a1c14 |
| [shared/BIOFIZZ_STARSONLYFLY_R01.hpp](../../../shared/BIOFIZZ_STARSONLYFLY_R01.hpp) | c5bccb8cbaf17597c14ac3444811d84c1fd7bdf4 |
| [tests/BIOFIZZ_STARSONLYFLY_R01_test.cpp](../../../tests/BIOFIZZ_STARSONLYFLY_R01_test.cpp) | 4c12e18f712bea8ef30ec42529caa7de89141b0b |

## Five typed witnesses

| Bit | Star | Actual invocation and qualification |
|---|---|---|
| 1 | SOUNDSTAR | SOUND::generate: TWANG/REGISTER, FM-PSK, SHADOW and codec profile evidence. Observed profile contradiction FAIL; profile incomplete HOLD; available codec plus PASS yields PASS. |
| 2 | SAMPLESTAR | Actual SAMPLESTAR::evaluate including existing five-face pyramid. Original sample index, 48 kHz rate and raw reference PCM must agree with oscillator math. Known disagreement, profile FAIL or inner gate FAIL gives FAIL; otherwise nested candidate and codec required for PASS. |
| 4 | DOBE | Actual SOUND::mix: spatial vectors and EQUALIZER scheduling. Explicit linked source must appear once, active, at same oscillator frame and rate, with identical reference/shadow PCM and BLEND. Valid frame without matching link FAIL. |
| 8 | CRYPTOSTAR | Actual public-arithmetic evidence adapter. Available calculation PASS; missing operands/modulus/selector HOLD. |
| 16 | 3D-BOOL | Independent supplied reference for both selected quadratic outputs. Comparison PASS/FAIL or absent reference HOLD. |

All five are distinct evidence roles, not five independent implementations: the latter two share one CRYPTOSTAR calculation and the audio roles reuse existing arithmetic. No mathematical, cryptographic, or statistical independence asserted. Gate fusion uses existing PENTAGONAL-AND: known FAIL dominates HOLD, all five PASS yields local candidate readiness. Underlying SAMPLESTAR's combined unavailable predicate semantics remain unchanged, including masking of some nested failures when data is unavailable; original evidence retained. No outer observation override. Nonzero cycle and linked voice required; IDs are local labels, not authenticated identity. Math leaf has five state slots and checked enum domain. Both masks bounded 0..31, shifts 0..4. No additional numerical narrowing.

Original SOUND and SAMPLESTAR inputs retained in their witnesses, mixer input retained alongside output, CRYPTOSTAR input retained in its witness. Matching checks use the original oscillator sample index, not the independent SAMPLESTAR scheduled index (delay retained, not a synchronization guarantee). Reference PCM agreement is discrete equality, not proof of analog equivalence or accuracy. Frame may include other voices within existing 128-voice inventory. Compare oscillator math even if codec unavailable so known mismatch remains visible. Same-frame mixing is model evidence, not physical audio. Arithmetic reference may be synthetic, not an RSA key. No audio phase key reuse as crypto key, no signature claim, no private-key recovery, no secret handling, no new key provisioning. STARSONLYFLY does not import or activate the RSA4096 CNG provider, nor authenticate audio payloads. No claim of security from combining these modules. Any malformed subrequest rejects without modifying caller output; valid missing/failed evidence is retained. No persistence, replay protection, external effects or authorization.

## Regression and qualification

Exhaustive math fixture: 243 valid ternary combinations, expected 1 PASS, 31 HOLD, 211 FAIL; one invalid enum rejection. Independent author-side combinatorial enumeration confirmed these counts; native fixture not executed. Integrated fixture: 12 valid scenarios (one baseline, four HOLD, seven FAIL including simultaneous missing/known fail), one retained baseline seed, six malformed controls. Total 263 authored top-level calls excluding compile-time re-evaluation and nested arithmetic; selected retention fields checked rather than bytewise output comparison. Baseline synthetic PCM 32767, shadow -32768, modulation difference 1858560 Hz squared, DOBE vector (0,2000000), one active voice, output y=32767; public synthetic N=23 X=5 Y=2 bit=1 yields (10,4), not a real RSA modulus. Frame source retained in separate struct, no heap added. Full native MSVC x86/AMD64 /Od /O2 execution, binary and transitive dependency audit, CRE/STD/CRT/POSIX proof, stack/page/aggregate 4 GiB accounting, CTest registration, independent PENCE/POSH and accessibility review all NOT_TESTED. No performance, real-time, acoustics, encryption, or release qualification. Author-selected mapping, PCM/time link, fail/hold policy reuse and test domain disclosed; user approved additive fusion, not release. Existing commercial names remain internal exploratory labels. No workflow dispatch, merge, historical mutation or release. RELEASE HOLD. Chosen, never assumed.
