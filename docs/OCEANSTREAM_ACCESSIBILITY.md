<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->

# OCEANSTREAM Accessibility and Navigation Contract

SPDX-License-Identifier: 0BSD

Status: EXPLORATORY | RELEASE=HOLD
Review: HUALAO-001 / HUALAO-002 / HUALAO-003

## 1. Purpose

Accessibility is a continuous engineering requirement throughout OCEANSTREAM. Access to scheduling, evidence, decisions and participation shall not depend on a particular sensory or motor ability.

Accessibility dependencies shall be cultivated before dispatch.

## 2. Existing authoritative contracts

- [Accessibility policy](../ACCESSIBILITY.md)
- [PENTAPI](../diaery/PENTAPI_ACCESSIBILITY.md)
- [THAILONGA SEAL3](../diaery/THAILONGA_SEAL3_ACCESSIBILITY.md)
- [HUALAO HINTS](HUALAO_ACCESSIBILITY.md)
- [OCEANSTREAM project charter](OCEANSTREAM_PROJECT_CHARTER.md)
- [Opt-in low-effort adapter](../diaery/pentapi_low_effort.hpp)

## 3. PENTAPI interaction lifecycle

1. ROOT: Select a primary navigation category.
2. BRANCH: Select a subordinate category.
3. TERMINAL: Explicitly activate one available action.
4. NULL: Automatically deactivate the completed selection.
5. RESET: Automatically return to ROOT.

NULL and RESET shall not erase evidence, alter task identity or require additional user activation.

Normal menu navigation targets no more than three deliberate menu selections when the target page is directly resolved. Explicit paging and other user-chosen navigation may require more.

Consequential operations shall retain appropriate authorization boundaries.

## 4. THAILONGA SEAL3

- Expose only one active terminal action page.
- Permit no more than four terminal actions per page.
- Maintain predictable control placement.
- Reserve AIRGAP for inactive content.
- Reject stale or hidden control activation.
- Maintain permanent ROOT and audit controls.

## 5. HUALAO accessibility requirements

| Dimension | Acceptance requirement |
|---|---|
| KEYBOARD | Every action is reachable without a mouse. |
| FOCUS | Focus remains visible and returns predictably. |
| SCREEN_READER | Controls and results have meaningful accessible descriptions. |
| TEXT_ALTERNATIVE | Every informative diagram has a complete nonvisual equivalent. |
| CONTRAST | Meaning never depends on color alone. |
| REFLOW | Navigation remains usable under magnification and narrow layouts. |
| REDUCED_MOTION | No required animation or timed gesture. |
| EXIT | Users can leave or reset without losing evidence. |

## 6. OCEANSTREAM MOSS integration

Proposed prerequisite: M08 / HUALAO.

M08 is a shared accessibility prerequisite for user-facing OCEANSTREAM components, not an eighth stone.

Each affected component shall reference the canonical M08 record rather than duplicate the accessibility qualification.

Scope-specific dependency edges require evidence.

UNKNOWN or FAIL shall hold the affected accessibility qualification. Neither condition implies deletion of existing work.

## 7. ALONZ evidence custody

Retain source revision, control identity, explicit user action, observed outcome, test protocol, expected and actual results, independent qualification receipt and outstanding barriers.

A reset changes navigation state, not historical evidence. PENTAPI last-action state is not a durable ALONZ ledger.

## 8. Acceptance tests

- [ ] ROOT remains directly accessible.
- [ ] Targeted menu navigation meets the proposed three-selection budget.
- [ ] No more than four terminal actions are exposed.
- [ ] Hidden and stale actions cannot be activated.
- [ ] NULL and RESET preserve prior evidence.
- [ ] Keyboard-only navigation passes.
- [ ] Physical focus restoration passes.
- [ ] Screen-reader navigation and announcements pass.
- [ ] Switch scanning passes.
- [ ] Eye-controlled pointer navigation passes.
- [ ] Magnification, contrast and reflow pass.
- [ ] Reduced-motion operation passes.
- [ ] Native MSVC C++20 regression tests pass.
- [ ] Independent HUALAO review is recorded.

## 9. Outstanding barriers (HUALAO-002)

| ID | Barrier | Proposed priority | Correction |
|---|---|---|---|
| B01 | Physical focus restoration unverified | High | Verify actual focus |
| B02 | Status announcements unverified | High | Test screen-reader announcements |
| B03 | Switch and eye access untested | High | Test deliberate activation |
| B04 | Redundant single-branch choice | Medium | Offer explicit shortcut |
| B05 | AIRGAP whitespace under magnification | Medium | Preserve layout without excessive scrolling |
| B06 | Local state is not durable audit | High | Separate evidence custody |
| B07 | Contrast, reflow, target size unmeasured | Medium | Test actual layouts |

Priorities are design estimates, not measured user impact.

## 10. Low-effort navigation (HUALAO-003)

Proposed opt-in routes:

- PENTAPI3: ROOT, BRANCH, TERMINAL (three activations).
- PENTAPI2: ROOT, TERMINAL (two activations when branch/page is unambiguous).
- PENTAPI1: explicitly labeled direct TERMINAL action (one activation).

All routes preserve logical location, explicit invocation, NULL and RESET. Route preferences are voluntary. Selection of a preference does not execute an action. Activation counts are design targets, not measured effort.

The additive adapter reuses existing PENTAPI and SEAL3 functions. locate resolves a valid location without invoking an action; record accepts a visible, coordinate-matched action and caller-supplied invocation/outcome. The caller must establish authorization, actual outcome and current menu generation. Same-coordinate stale events are not independently prevented by this adapter. No native UI caller migration is included.

Compile-time fixtures are authored for target coverage, standard/direct location equivalence, invalid targets, absent invocation, hidden actions, successful and failed outcomes, repeat completion rejection at ROOT and evidence retention on reset. Compilation and actual UI qualification remain NOT TESTED.

## 11. Qualification limitations

Source inspection and interactive prototypes do not establish assistive-technology interoperability, native execution or legal accessibility compliance.

Unperformed tests shall remain NOT TESTED.

RELEASE=HOLD until applicable qualification is established.

Failure never becomes policy.

Chosen, never assumed.
