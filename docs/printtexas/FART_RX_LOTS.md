# PRINTEXAS FART RX
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Existing PR 454, branch milletstoned/application-r01.
Starting HEAD 3e87484b13340c5e20e96cde4de8d9890a02f9c2.
Existing TX and RX_DREAM preserved. User-mode WIA client, not an installable driver.

| Lot | Scope | State |
|---|---|---|
| FART.01 | Bounded native WIA enumeration | Source candidate |
| FART.02 | Exact unique device ID selection | Source candidate, fixture authored |
| FART.03 | Read-only device capabilities/status | Pending |
| FART.04 | Explicit authorized scan transfer, cancellation | Pending |
| FART.05 | Immutable original bytes, SHA-256 and durable custody | Pending |
| FART.06 | Validate actual pixel format and stride | Pending |
| FART.07 | Derived four-channel reversible packing; no Q | Exploratory |
| FART.08 | RX_DREAM integration and PDF publication | Pending |
| FART.09 | Native MSVC/CTest and hardware qualification | Pending |

User-reported Brother HL-L2395DW baseline: HTTP eSCL ScannerCapabilities and ScannerStatus returned 200, state Idle under static IPv4. WIA listed Microsoft eSCL, WSD and Brother LAN registrations in Windows PowerShell 5.1. Unicast short-name DNS and local HTTPS trust failures observed; neither attributed to PaperPort. No private addresses, serials or raw captures included. Scanner acquisition not yet demonstrated.

FART palette: TORQUE FFFF00, MIRAGE 800020, CYAN 00FFFF, MARINE F3F4F5. Ordered conceptual fusion; no calibrated spectral or NTSC claim. Preserve original bytes separately. No Q added to this transform; unrelated existing Q contracts unchanged.

Native Windows, CMake 3.30.0, MSVC C++20:
    cmake -S ci/fart_rx -B build/fart_rx
    cmake --build build/fart_rx --config Release
    ctest --test-dir build/fart_rx -C Release --output-on-failure

No build or test receipt claimed. WIA COM enumeration may use the installed provider's network transport; no direct network imports added. Explicit host invocation only; no scan, printing, automatic default selection, network reconfiguration or certificate bypass. Windows SDK compatibility, COM behavior, linking, actual device selection, physical acquisition and repository-wide gate integration remain HOLD. No merge.

## Batch 02–03 successor checkpoint

Batch 02 HEAD cf6f1a91c2e1c37d5c33c03e9e58eff405b3b45d reconciled on existing PR 454.
FART.03: native read-only WIA item property inspection candidate, reports current resolution and extent, not supported ranges. Operational state remains UNKNOWN.
FART.04: explicit request/attempt/receipt contracts and callback prototype; acquire_bmp deliberately returns HOLD/E_NOTIMPL. Bounded exclusive-create stream, durable intent, native download and cancellation qualification remain outstanding. No scan performed.
FART.05: bounded-memory native BCrypt SHA-256 file readback candidate and matching custody contracts. Actual durable original storage, independent file identity/readback, known-answer runtime fixtures and power-loss testing remain outstanding.
FART.06–09 unchanged. Prior rows above retained as historical batch 01 state; this section is the successor status.
Native MSVC/CTest NOT_TESTED; no physical scanner access or merge. No direct networking or new workflow.

## Batch 04: FART width family

Starting HEAD a2506af95609f11f048989f8553f519d06649692 reconciled.
FART.07 source candidate: four unsigned equal-width lanes in TORQUE, MIRAGE, CYAN, MARINE order; MSB-first canonical byte stream. FART8/16/24/32/64/128 use respectively 2/4/6/8/16/32 bits per lane. FART128 is 16 bytes of payload, not a compiler-specific 128-bit integer. Unused storage bytes must be zero. Packing is exact and reversible only for already representable channel values; out-of-range input rejected, no silent truncation, no automatic sensor quantization or precision recovery. This is an encoding proposal, not a physical laser fusion, color calibration, standardized pixel format or NTSC model. No Q.
One explicit batch accepts at most 128 records; record 129 is rejected without mutation, no implicit rollover. This is a user-selected software limit, not a medical threshold. Width and batch length are separate dimensions.
Fixtures authored for all six widths, canonical byte examples, out-of-range rejection, padding rejection and 128/129 boundary. Native MSVC/CTest NOT_TESTED. FART.06 source pixel admission, FART.04 bounded physical transfer, FART.05 durable custody, FART.08 integration and FART.09 qualification remain outstanding. RELEASE HOLD.

## Batch 05: GOLDILOCKS / Vec9a
Starting HEAD d6cc2947cc4945ab5164b714c1e3911e8e80eeb7 verified. Existing Q99 PRINT_QUEUE uses 99 pending descriptors, not owned PDF bytes, and separate active pipeline lanes (shared/PRINTEXAS_QEASER_DRIVER.hpp, tests/PRINTEXAS_Q99_test.cpp). Preserve Q99 and existing replay/custody contracts unchanged. New GOLDILOCKS FIFO is an independent candidate, not an operational replacement.

Queue-local Vec9a is a new nine-integer value projection: room, floor, wing, serial, source, revision, length, kind, seal. Existing SWE::DONBASS::Vec9a (blob 51fd6a499160b8c87f079f805217bae2115c0330) contains floating fields, timing Q/zQ and self-pointer B, so direct copying into a pointer-free blob would violate the requested boundary. Other existing VEC9A types in SUMINSTAR and rWREX are distinct and unchanged. No Q timing variable or stored pointer in the new record; no claim of equivalence to existing Vec9a. Explicit conversion/integration review pending.

FLAT = 128 rooms; HOUSE = 128 floors x 128 rooms; MANSION = 128 wings x 128 floors x 128 rooms. Integer ordinal = (wing*128+floor)*128+room; inverse uses quotient/remainder. Only FLAT allocates actual FIFO slots; larger topologies are bounded coordinate models, not allocated storage or automatic overflow admission. One serialized owner, FIFO head only, no hash map, fixed owned blob bytes up to 4096 per slot, separate metadata. Full at 128 outstanding records; retire requires matching terminal witness, then slot can be reused under fresh serial. This queue depth limit differs from the nonrolling FART batch limit of 128 total records. Seal is caller-supplied identity, not cryptographic authentication. No crash durability or native concurrency claim.

User latency hypothesis: one factor of three per extra nesting layer (relative cost 1,3,9). Not an empirical latency bound; actual cost depends on implementation, workload, cache, I/O and scheduling. No pointer/hash map claim generalized to other queue implementations. Benchmark flat versus nested traversal under equal workload, record visits and measured native ticks separately, freeze sample count and protocol before comparison. No tests executed.

FART.04 physical acquisition and FART.05 durable original custody remain pending; GOLDILOCKS is an additive queue candidate, not permission to dispatch. Native MSVC/CTest and integration with TX/RX remain HOLD. No main change, no merge.

## Batch 06: HYPERNION R01 / Vec9a R02 research matrix
Starting HEAD da173bdcc162174c5d7ae9c8e89ee50df78c2fdf verified. User names four families 5-qs, 5-ps, 5-pqs and 5--qqpps. Exact HYPERNOVA source was not located by scoped repository code, commit and PR searches, or by matching changed paths of PR 454. Do not claim historical equivalence or absence from all refs. Related inspected sources: labs/MILLETSTONED/HYDRONOVA_R20.hpp (blob 4d624881342ee7ff8a53130eb0f5e6e658252d8a), HYDRONOVA_CUSTODY_R20.hpp (1c5d396d95ad74f19623f4685e06feebd28bd15c), PENTAGONAL_XOR_R21.hpp (7b3d8cb0f3140e77a2ab16fcace4f8c99549f14d). HYDRONOVA has five ordered children and fuse/unfuse, and custody links; PENTAGONAL_XOR retains five-period accounting. These inspire a separate five-station candidate, not recovered HYPERNOVA source.

Preserve exact user matrix: ROOM=INT, FLOOR=FLOAT, WING=CHAR-ARRAY; SERIAL=PARALLEL, SOURCE=PROVANARD, REVISION=STRING; LENGTH=ORDER, KIND=PAYBAND, SEAL=TREASURE. Historical Intel correspondence unverified. New header registers labels only; typed serialization, parallel execution and conversion into canonical GOLDILOCKS records remain open. No R01 mutation.

Proposed interpretation: 5-qs review witnesses, 5-ps implementation witnesses, 5-pqs reconciliation, 5--qqpps second Q/P pair plus final reconciliation, per five ordered stations. Q in this evidence vocabulary is not a timing variable added to FART or GOLDILOCKS. Candidate checks six witness records per station for PASS, nonzero source/revision, pairwise distinct source labels within the station and same revision. No authenticated independent review, cross-station independence, cryptographic digest binding or actual operation inferred. Failed compose leaves output unchanged. Fixtures use synthetic PASS labels, not qualification receipts. No actual P/Q operator execution established.

Native MSVC/CTest NOT_TESTED; FART.04 physical transfer, FART.05 durable storage, FART.06 pixel validation, FART.08 TX/RX integration, GOLDILOCKS recovery and HYPERNION typed execution/qualification remain outstanding. Existing LOT41 R30 custody remains OPEN. No main change, new branch, new workflow or merge. RELEASE HOLD.

## Batch 07: SIREDWIN / CEREWDIN / FAECALCULATOR
Starting HEAD 4970bd8e96a27cf52abeafb1f692c1ba783a1c10 independently reconciled. User exploratory FANON: HYPERNION active interactions versus frozen evidence; four founders form HYPERNOVA and an independent fifth FREEKAZOID; SIREDWIN is a jig, not a 3D pyramid; CEREWDIN is the fifth of the separate four-face orbital topology; FAECALCULATOR uses BooleanSTAR Ps only. Names and provenance preserved without asserting physical stellar origin, maximum entropy, atomic orbital radius prediction or historical cartoon etymology. No simulated dynamics, founder fusion implementation or pyramid embedding yet.
FAECALCULATOR source candidate reuses shared/SCANNINGSTAR.hpp at blob 9cbabd7fdc6d67e79333f1b00302f06cf8d65353: five P computation lanes, no Q family or timing field in the calculator. P1 normalize nonnegative rational radius, P2 exact coefficient of pi*r^2, P3 exact coefficient of pi*r^3, P4 atomic-number and mass-number integer arithmetic, P5 subshell/shell theoretical capacity. All five computations must succeed; failure leaves output unchanged. P assignments are assistant-selected implementation choices, not recovered historical definitions. Existing HYPERNION Q/P contracts preserved, not executed by calculator. No physical inference from numerical success. Existing rational R02 source consulted; separate unsigned bounded arithmetic rejects overflow rather than silently rounding.
Established math: pi*r^2 is circle area; pi*r^3 is cylinder volume when height=r, not sphere volume. Symbolic pi coefficients are exact within representable rational limits; progressive decimal pi bounds not implemented. Atom: for integer mass number A>=Z, 1<=Z<=118, N=A-Z and A mod Z=N mod Z. Arithmetic does not verify isotope existence; average atomic weight is not an integer mass number. Subshell capacity 2(2l+1), 0<=l<n, and shell maximum 2n^2 are theoretical quantum-state counts, not occupancy or shell radius. Separate exploratory PLANQUE output (A mod Z)*1000/3 nm is not physical Planck length, orbital distance or scientific calculator output. 100METRIC unit unresolved. 
Fixtures authored for 3/2 radius, carbon-13 arithmetic, invalid inputs, overflow, shell/subshell sum, separate PLANQUE. Native MSVC/CTest NOT_TESTED. No release qualification, scanner access, merge or main mutation. Existing LOT41 R30 custody and FART.04-06/08 remain open. RELEASE HOLD.
