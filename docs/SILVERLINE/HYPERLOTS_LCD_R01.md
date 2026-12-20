<!-- SPDX-License-Identifier: 0BSD -->
# LCD HYPERLOTS R01 / CURRENT routing candidate
Base: PR453 edfed842f823fc2b70aa34726d4ff6bcfbf3cab9. Fresh logical base, not a Git rebase or branch reset. Prior LOT/BIGLOT scheduling is retired for active routing; every source, note, reference, witness, failure and frozen head remains intact. RELEASE HOLD.
## LCD method
LCD means least common denominator, computed by LCM of reduced positive rational denominators, not GCD grouping of unrelated work. For this project's declared cadence 100 Hz input, 60 Hz presentation, 300 Hz TINTIN, LCM(100,60,300)=300 ticks/s. Input every 3 ticks; presentation every 5 ticks. Tick duration 1/300 second is rational, not rounded integer nanoseconds. This is a logical common grid, not a physical clock or requirement to force unrelated work onto it. A 10 ms tail equals 3 ticks; its use after DUTCH_FOLD retirement is unresolved, not silently reinstated. Reject zero denominators and overflow; do not combine incompatible units.
A hyperlot is a dependency-normalized qualification package, not an equivalence class of people, source identities or evidence. Define each requirement once, link all consumers. No deduplication by name alone. Distinct provenance stays distinct.
## Fresh hyperlot routing
| Hyperlot | Scope / prior routing | Admission and remaining work |
|---|---|---|
| LCD-H00 FOUNDATION | B5 BIOMIZZ, exact rational, ZED, BOOLEANSTAR, OBDD | Checked arithmetic, fixed decision variable order, evidence HOLD distinct from FAIL; 5PSTAR + 5QSTAR proposed |
| LCD-H01 TIME | B1 CONCERTO/ANNUM/RUSHHOUR, B4 TINTIN cadence | Exact temporal grid and source clock custody; 10 ms presentation policy unresolved |
| LCD-H02 MODELS | B2 LAW/risk, B3 KINGCHARLES | Preserve model-specific units and assumptions; no inferred empirical validity |
| LCD-H03 EXECUTION | B4 UNICORN geometry/raster, B06 SHADERS, ECOPTIC, OCTAPLEX, Q06.06/11 | Native worker dispatch candidate, dedicated guard and restoration failure review, CTest wiring outstanding |
| LCD-H04 MEMORY | PREBREKKI, MEMORYGON, POINTERS, Q06.05/10 | Private shared owner candidate; migrate existing flight pools, account all staging/stack/host overhead under 4 GiB; no process cap verified |
| LCD-H05 RECOVERY | TX_RING, ENDLESS_COREAO, QUARTERBACK, JUGGLER, BUMPMAPPING, Q06.04/12 | Journal model committed; native persistence and concurrent recovery open; THAIZARKEEPERS/REEL_TIME interfaces require source review |
| LCD-H06 FRAME | HAODA, FIVE_LANES, TORNRADAM, OC7, Q06.03/13 | Canonical variable envelope, 5PSTAR/5QSTAR, independent authentication, replay admission, atomic publication; IEEE correspondence only |
| LCD-H07 NETCODE | OSI/OBDD, ZIPPER, MAGNETS, 64-GON, LEX | Proposed; local observer XY, other participants independent; 128 logical units, not physical radians; presentation markers not identity; retired remote composite and DUTCH_FOLD not reintroduced |
| LCD-H08 EVIDENCE | Q06.01/02/07/08/09/14/15, NERD BENCH, SILVERHAND, PRECISION | Native exact-head build and CTest receipts, actual benchmark, independent review; no release promotion |
## Dependency order
H00 precedes H01/H02/H03/H04; H01 and H04 support H05/H06; H03 and H05 support H06; H06 and H01 support H07. H08 consumes evidence from every package and gates release. Evidence may be collected throughout; HOLD is not removed by rebatching. Cross-package links do not duplicate canonical work items.
## Historical source register
- docs/SILVERLINE/ONE_LOT.md: 36 historical partitions, retain original states.
- docs/SILVERLINE/BIGLOTS_R01.md: H1–H6 historical and B1–B6 active snapshot; 44 paths at b1879d16fd01ed5a995c206363145d45a2567603.
- docs/SILVERLINE/BIGLOT_B06_R02.md: twelve numbered source submissions and introduction commits.
- docs/SILVERLINE/BIGLOT_B06_QUALIFICATION_R03.md: Q06.01–15 and outstanding gates.
- docs/SILVERLINE/BIGLOT_B06_EVIDENCE_R04.md: exact-head workflow observations; no B06 native receipts.
- Q06.10 private owner 94248d94531a936cb93455b0ec5848037ca2ec5a; Q06.11 dispatch 71ad2eebcb3f4af973ff2f3c1e2de2644c6c7c9e; Q06.12 journal edfed842f823fc2b70aa34726d4ff6bcfbf3cab9.
- IEEE literature references from discussion: 802.3, 802.1Q, 802.1AX, 802.1AE, 802.1CB, 802.1AS, 802.1X; maintenance register https://1.ieee802.org/maintenance/ . Full clause and errata verification remains open; no conformance claim.
## Policy and boundary
MSVC-only C++20, 0BSD, native/offline, 4096-byte pages, 4 GiB aggregate policy, frozen heads and main unchanged. Five logical lanes, 6:6:6 functional topology, conditional OCTAPLEX. No destructive edits, no source moves, no workflow changes, no qualification waiver. This is a routing overlay, not exhaustive repository inventory. New proposals from discussion remain proposals; no new executable code in this commit.
