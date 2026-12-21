<!-- SPDX-License-Identifier: 0BSD -->
# RF.22 SILVERHAND.03 / source custody audit RF11–RF15
RELEASE HOLD / SOURCE READBACK ONLY. Fixed baseline 74821cd81cb70412999db05752d70c00d1788aba; parent d7bf500dd762b6d2cba5a617761c2135a3a0d3d3. PR update 2026-12-21T08:04:33+00:00 (repository timestamp, not execution time). GitHub comparison ahead 2, behind 0, merge base equals fixed baseline; only SILVERHAND.01 and .02 audit documents added, 63 lines, zero deletions. Parent reconciliation by provider comparison rather than duplicate current-head reads or independently authenticated trees.
## Source receipts
| Path | GitHub-reported baseline blob |
| --- | --- |
| shared/GLONASS_RADIANT_SPECTRUM.hpp | 4de15532e53a0d9ca83ec200cd85ab4aeee376c7 |
| tests/GLONASS_RADIANT_SPECTRUM_test.cpp | 6a7345554b4ea94cee8e614d47c922f812ad6ca2 |
| docs/RADIANT/RF11_SPECTRUM_QUALIFICATION.md | ab983aa7ebd4bf3026fc35042255183d1d5a3c24 |
| shared/GLONASS_RADIANT_FILTERSTAR.hpp | 4b95238f0a1b6f829c6ebbd5e143bb5f64204609 |
| tests/GLONASS_RADIANT_FILTERSTAR_test.cpp | 45e074eba66dc122b8bb27b8a41aad990ca4a1fc |
| docs/RADIANT/RF12_FILTERSTAR_QUALIFICATION.md | 92b64e5ec198c6ca421ec4cbecde337e25902557 |
| shared/GLONASS_RADIANT_MODULATION.hpp | deb1de8e2dfdfacee17c225964a6c074b1028c23 |
| tests/GLONASS_RADIANT_MODULATION_test.cpp | 0efda8f0babb409ed50d55512354eef54949c817 |
| docs/RADIANT/RF13_MODULATION_QUALIFICATION.md | ca7b40e7d5974c2c2aa806e21390e9a9182adf34 |
| shared/GLONASS_RADIANT_MULTIPLEX.hpp | a29997334d4e456885f7fce73290cc8ba8dc1bdb |
| tests/GLONASS_RADIANT_MULTIPLEX_test.cpp | ed3791111dd3f560a6ae2d3175f75c2332bc4e1d |
| docs/RADIANT/RF14_MULTIPLEX_QUALIFICATION.md | 45985947f76de140c6e6c365cc40650e2f44e336 |
| shared/GLONASS_RADIANT_SIDECHANNEL.hpp | 5fb18cbf122d9091e46dfccf288c34bd1be30404 |
| tests/GLONASS_RADIANT_SIDECHANNEL_test.cpp | 5cdc0be294a52f763a0593c22fec73b14940281f |
| docs/RADIANT/RF15_SIDECHANNEL_QUALIFICATION.md | 1beb2bcdac45e9b39f7c88fcc9810cf9ae9f03c9 |
15/15 SPDX declarations 0BSD, 5/5 standalone int main entry points, 5/5 header RELEASE_HOLD=true, 5/5 qualification documents authored-not-run. Ten header/test blobs match their respective historical qualification receipts; RF11–RF13 document blobs match subsequent lot anchors, RF14 header matches RF15 anchor. RF14/RF15 document identities recorded from baseline readback, not independently authenticated historical receipts. No independent hash or complete dependency tree authentication. Governing records remain those cited in SILVERHAND.02, not re-read in this batch.
## Authored oracle coverage and open gates
| Lot | Source-visible coverage | Unresolved |
| --- | --- | --- |
| RF11 | 6561 complex blocks with explicit forward matrix, inverse roundtrip, 289 alias pairs, four bins, known sampled tone and invalid/capacity rejection | independent Parseval, fractional rate/extreme capacity, independently generated alias samples; no analog reconstruction or physical clock evidence |
| RF12 | 81 kernels, 1944 convolution steps, 81 gain bounds, 324 bin checks; alias and capacity sentinel checks | history integrity, coefficient transition policy, fractional extremes, quantization and between-bin response; fixed kernel required for time invariance |
| RF13 | 729 AM cases, 648 nested positive-gain inverses, 33 PM indices, 2312 FM cases, negative/capacity fixtures | multi-interval FM, filter integration, malformed inputs, arbitrary-angle accuracy and physical calibration; zero gain noninvertible |
| RF14 | 80 blocks, 320 nested sample/bin cases, independent inverse matrix, zero-valued occupied symbols, reversed input order, collision and malformed plan rejection | occupied-bin tampering needs authenticated independent custody; timing/noise/physical channel isolation unqualified |
| RF15 | 500 logical windows, 1000 tick cases, SC01 regression invocation, lifecycle and occupied-bin oracle comparison | external Q authenticity, independent expected symbol custody, durable replay, clock/deadline evidence, resource lifecycle; no complex-block to PENTIBIT binding |
## Authority boundaries
RF11 forward DFT unnormalized, inverse divided by four; RF14 synthesis retains factor 1/4. RF12 finite rational FIR bounds do not guarantee finite-representation success. RF13 uses explicit modeled gain/phase/rate, not live carrier recovery. RF15 preserves SYN_ACK/MAIN/SYN equal thirds; MAIN must establish Q timing concurrence before SYN; supplied matching Q alone not authenticated concurrence. Existing SC01 transition authority retained. FRESH, CLEAN and authoritative MAIN publication remain distinct. Q_TIMING, Q_RF and Q_YIN distinct. No live transmission, security bypass, authentication removal or physical claims. Preserve verbatim: 2 phases + 1 crown + 3 transitions + 3 arcing deltas + 2 sigmoids, corresponding to east-west and north-south directional organization.
## Disposition
Authored loop counts only, no observed passes. CTest registration not refreshed; qualification documents require native exact-head MSVC execution. SPDX lexical observations do not establish license compliance. Preserve original nine-triangle topology, AC hinge and independent AD/CD witnesses, existing authentication and frozen references, original V01 queue, offline native Windows MSVC C++20, STD-free core, 0BSD, CMake 3.30.0, PowerShell 7.7.0, 4096-byte pages, aggregate 4294967296-byte runtime cap, logical capacity 34359738368 bytes. No source or workflow modification; historical workflow failures not refreshed. After verified commit: source audit 43/61, batches 3/5, RADIANT candidates 21/24, accepted 0/24, V01 initial review 14/20, accepted 0/20, .15 partial through .20 outstanding. Next SILVERHAND.04 RF16–RF20. RELEASE HOLD.
