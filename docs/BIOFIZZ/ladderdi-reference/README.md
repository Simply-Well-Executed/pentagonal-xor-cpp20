<!-- SPDX-License-Identifier: 0BSD -->
# BIOFIZZ LADDERDI R02 / all nine historical lanes
FICTION ONLY. RELEASE HOLD. Explicit user direction to include R, Rust and all other LadderDi lanes authorizes these source-only companion transcriptions in PR453. It does not authorize foreign runtime execution, dependency installation, active dispatch migration, license exceptions, release or modification of frozen refs. Existing LADDERDI-002 and NonaDi runtime self-exclusion remain intact. The .js source may trigger NONADI or other exclusion gates; preserve those gates and HOLD, no bypass.
Baseline 00adb9d0a0c802a915448fb75a49a370aeffc5cd. Canonical C++20 authority shared/BIOFIZZ_TRICENTENNIAL_FICTION.hpp blob a15c873d7635a99b0608b0dfe2b4aff883f66661; C7 witness shared/BIOFIZZ_C7.h blob dedb6ae14a8a6e9a5efde60e78d02421fea84935; R01 ledger cba002d6b35340b8a47f98ca1e84e958c45a3340. Native migration document blob 88f007549b1ffcafa8365c3adb92b3064da65124. No replacement of historical BIOMIZZ ports.
| Lane | Reference | Runtime status |
|---|---|---|
| HeptaDi | biofizz.lua | Lua 3L candidate syntax, unverified |
| OctaDi | biofizz.py | Python 2/3 source only |
| NonaDi | biofizz.js | JS source only; Node/npm excluded |
| EnneaDi | biofizz.rs | Rust source only |
| DecaDi | biofizz.go | Go source only |
| UnDecaDi | biofizz.asm + UnDecaDi_test.cpp | MASM x64 / MSVC linkage unverified |
| HenDecaDi | biofizz.R | base R source only |
| DoDecaDi | biofizz.pl | Perl source only |
| TriDecaDi | biofizz.ml | OCaml source only |
All nine transcriptions use a deliberately reduced U16 common comparison profile: exact integer 0..65535, revision and count must not wrap. This is not full U64 C7 parity. Archive fields subject, revision, tick, count; event fields subject, revision, tick, magic ID, choice. Status HOLD=0, STORY=1, REJECTED=2. Script/value-returning sources return prior archive on non-success; C7/MASM caller-owned output remains unchanged. These conventions differ in ABI but preserve nonmutation of original archive; compare normalized event outcome rather than raw return representation. Inputs are fixed typed numeric tuples/arrays; arbitrary malformed host objects not in scope. Lua historical syntax and host math support need independent review. All route IDs 0..9, mode 0 UP and 2 LTR ascending, 1 DOWN and 3 RTL descending, 4 CENTREX 4,5,3,6,2,7,1,8,0,9. Invalid route sentinel 10. Every source includes both route and event logic. Each fixture specifies 50 route visits and 40960 event combinations, plus bounded negative samples; these are expected cases, not observed receipts. Some fixtures test route uniqueness instead of exact ascending/descending order; fuller independent comparison and boundary tests remain open. No inverse API promised for these reference lanes.
R01 C++20, C7/C11, XHTML and PowerShell remain unchanged. No new foreign execution or workflow dispatch. No actual scientific, biomedical or clinical implementation; no 300-year lifespan prediction. Source license 0BSD; no runtime distributed, no vendor license clearance implied. No native MSVC/CTest or foreign interpreter execution performed. V01.01-.20 unchanged.
