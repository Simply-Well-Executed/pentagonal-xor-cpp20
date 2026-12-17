# BIOMIZZ LADDERDI standalone reference sources
SPDX-License-Identifier: 0BSD

Baseline c46693c169ac7017bdfa802a22db918adac46ccb.
Explicit user request authorizes source addition to PR452 only. Existing
LADDERDI-002 dispatch and migration policy unchanged. No interpreter or
compiler invocation, runtime bundling, dependency installation, workflow
activation or release admission. These source extensions may trigger
existing exclusion gates; do not bypass them. NonaDi source exclusion is
superseded for this BIOMIZZ reference by explicit user direction at baseline
4693d29ed6bbe3fd7e6dcb1132d7f9b3b342376c. Runtime admission remains HOLD;
existing NONADI-001 scanner still flags JavaScript and is not bypassed.

| Lane | Source | Intended coverage | Numeric bound |
|---|---|---|---|
| OctaDi | biomizz.py | seven C7 stations | U64 |
| DecaDi | biomizz.go | seven C7 stations | U64 |
| EnneaDi | biomizz.rs | seven C7 stations | U64 |
| HenDecaDi | biomizz.R | seven C7 stations | safe integer 2^53-1 |
| DoDecaDi | biomizz.pl | seven C7 stations | 2^31-1 |
| TriDecaDi | biomizz.ml | seven C7 stations | 2^30-1 |
| HeptaDi | biomizz.lua | seven C7 stations, candidate historical syntax | 65535 |
| UnDecaDi | biomizz.asm | three scalar stations only | U64 |
| NonaDi | biomizz.js | seven C7 stations, four 16-bit LONGA limbs | U64 |

Canonical mathematical authority remains shared/biomizz.hpp and bounded
reference shared/biomizz_c7.h. All foreign sources are unqualified
transcriptions; range and representation differences are explicit.
No full actuarial, statistical or ABI parity is claimed. The common
fixture is [1,2,3]: sum=6, product=6, mean=2/1, experience=1/2,
PIGMA=-1 for expected=1 observed=2, precision=50 for loss=50,
p=1/20 admitted and p=2/1 rejected. Expected results are not run receipts.
Lua historical syntax/runtime and MASM linkage remain unverified.
No active foreign dispatch changes. RELEASE HOLD.

NonaDi successor: fixed four-limb U64 arithmetic, five-limb division remainder,
eight-limb multiplication scratch, JEWEL complement roundtrip witness.
No arbitrary-precision built-in. Integer intermediates fit Number exactly;
ratios remain reduced limb pairs. word() only admits safe scalar integers;
larger U64 values enter as limbs. Inspired by OCEANSTREAM_PERT_LONGAS.hpp
(limb transport and complement witnesses), not identical to its gene model.
New representation protocol; prior commit retained. No Node execution.
