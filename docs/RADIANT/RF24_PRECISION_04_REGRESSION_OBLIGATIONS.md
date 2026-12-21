<!-- SPDX-License-Identifier: 0BSD -->
# RF.24 PRECISION.04 / implementation and regression obligations
RELEASE HOLD. Reviewed HEAD 0ff8a3ed194896052244c13ff175f016515685de; PR453 open draft unmerged; repository update 2026-12-21T16:47:02+00:00, not execution time. Separate merge snapshot 477fb5314c074ee8a31e051750da6488b677a2ed. Predecessor f36c7a2d59b160f2cd3bd4789b64af798e4d1638 reconciled: only PRECISION.03 added, 24 lines, zero deletions.
## Reviewed authorities
PRECISION.01 628a8c631238aa7090e27b531602d5459869a696; PRECISION.02 8a368b354f18b616756cd73bb53081783e976523; NATIVE.05 94d8ef0dd4cb5f09ceaee60d87e0e027ed5b120a; NATIVE.07 bfe5e84f44b15c22fa84638727b8a9a60398c7ca. Root CMake db2aa98ec437591ef60dd58248e8f1cc1078f481 and B06 test 39e79f278ddc96350144beb5256e3f55ba52748f re-read. Current B06 source has 73 distinct positive return diagnostics, not 73 independent CTest tests or observed passes. Diagnostics 60..73 preserve FOUNDATION, BIND, SEAL, TETRIS, rWREXvec9a, MAILBOX, RECOVERY, NERD_STORAGE, parallel, evidence, publication, network, SIDECHANNEL and FEARYAMID. Two existing B06 repeatability registrations and twenty opt-in RADIANT registrations remain distinct. Generated inventory unverified. No independent Git object rehash.
## Proposed supplemental regression matrix
All rows are prospective, not authored executable fixtures or observed results. Existing fixtures and source receipts in RF22 batches remain authoritative. Freeze input/domain, oracle, expected outputs, negative cases, protocol version, toolchain, resource scope and receipt format before execution. A failure does not change the oracle. All rejection paths must preserve outputs/state where the existing contract requires that behavior.
| Scope | Required supplemental fixture / acceptance |
| --- | --- |
| RF02 CALCI | extreme numerator/denominator, canonical zero, overflow and unchanged sentinel; independent exact rational oracle |
| RF03 COMPASS | determinant/dot and inverse orientation, separately reconstruct original topology |
| RF04 CROWN | illegal enum/state, stale generation, duplicate identity; no mutation on rejection |
| RF05 SOLIDSTAR | ordered trace, replay, backward time, coefficient capacity and independent expected state |
| RF06 ARCSTAR | fractional wrap and signed deltas, extreme denominator, full trace continuity |
| RF07 SIGMOIDSTAR | endpoints, reflection, monotonicity on declared domain, malformed report |
| RF08 BOOLEANSTAR | immutable scope and fresh independent receipts, stale eligible output never admits |
| RF09 HERTZMARK | exact cumulative cadence, overflow, boundary and actual clock uncertainty separately |
| RF10 QUADRATURE | rational extremes and norm capacity; off-grid HOLD; arbitrary angles only with new error contract |
| RF11 SPECTRUM | independent Parseval and alias vectors, fractional rates and checked output capacity |
| RF12 FILTERSTAR | history integrity, fixed-kernel impulse, transition policy, quantization separately |
| RF13 MODULATION | multi-interval phase sum, known nonzero AM inverse, zero gain noninvertible |
| RF14 MULTIPLEX | occupied-zero distinction, authenticated expected bin and corrupted occupied bin |
| RF15 SIDECHANNEL | authenticated epoch/Q, late/duplicate replies, exact boundaries, cleanup before release |
| RF16 DWDM | half-open touching/overlap, exact grid boundaries; physical guard and standards qualification separately |
| RF17 PENTIBIT | signed fractional canonical words and independent wire bytes, direct helper bounds, signature/replay and plan binding |
| RF18 MEMORYGON | cap+1, duplicate backing, allocator failure and full shared authority accounting |
| RF19 OCTAPLEX | partial launch, stale ticket, actual join/cleanup and independently observed eligible topology |
| RF20 SMURF | simultaneous all-max coefficients, independent provenance, unanimous wrong outputs and unchanged sentinel |
| RF21 PCMR | authenticate prior payload/history membership, ordered cut matrix, actual exclusive durable writer and replay |
## Concrete source findings and proposed narrow remediation
SMURF test blob 4efb1966c99a7a01d9fb362ff124db7218fef4a5 uses complementary A=i,B=255-i,C=255 at tick 4096. Add separate fixture with A=B=C=255, t=4096, expected 4279234815; also t=0 expected 255 and t=1 expected 765. Compare checked Horner, additive differences and independent literal oracle; reject 4097 without changing output. Preserve prior test unchanged until reviewed additive implementation. PENTIBIT header blob 87d99d3627de40043a1c1c17c1f95c905b6f279b directly indexes three consecutive words in write_exact/read_exact. Existing serializer offsets remain 3 and 18..41; valid general three-word extent requires at<=509 for 512 words. Proposed guard before indexing; test 509,510,511 and maximum unsigned index, unchanged sentinel on rejection. Do not imply general helper extent authorizes writing reserved canonical words. No out-of-bounds execution attempted. CMake opt-in archive-only early return ambiguity remains; proposed explicit incompatible-mode guard before early return, retain OFF default, WATCHGUARD and existing PRECISION authority. Require compatible pinned generator/toolset rather than assuming installed Visual Studio compatibility.
## Cross-program acceptance
Preserve B06 diagnostics 1..73, both named repeatability passes and original V01 queue. Require independent oracle and actual native receipts separately from repeated execution. V01.15 incidence and CLOCK provenance, .16 renderer separation, .17 units/historical definitions, .18 SD01 domain, .19 ANNUM root/consumer lineage and historical corpus, .20 integrated disposition remain outstanding. No supplemental fixture substitutes for original V01 prerequisite. Require exact source/tree, binary/toolchain identities, UTC +00:00, expected/observed, exit status, resource metrics, immutable logs and independent witness. Mandatory gate failure or missing evidence remains HOLD.
## Disposition
PRECISION.04 regression obligation matrix complete upon verified commit; implementation of proposed additions remains OPEN. No code changes, native tests, workflow refresh or physical measurements in this lot. RF24 documentation 4/8, RADIANT candidates 23/24, accepted 0/24; original V01 initial review 14/20, accepted 0/20; source audit 61/61, registration 20/20, generated inventory/native execution 0/20 verified. Next PRECISION.05 native execution blockers. Preserve all original fixtures, SC01, topology, authentication, frozen refs, 0BSD, STD-free offline native MSVC C++20, CMake/CTest 3.30.0, PowerShell 7.7.0, 4096-byte pages, aggregate 4294967296-byte runtime cap and 34359738368-byte logical capacity. RELEASE HOLD.
