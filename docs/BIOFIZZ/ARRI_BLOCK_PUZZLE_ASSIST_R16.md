<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# ARRI MAXIMUM ASSIST R16
RELEASE HOLD. Parent f56ba03bacab91d5bc7b04bdb878937f5e3c12ff, UTC parent 2026-12-26T23:57:42+00:00. PR #458. User explicitly requests a low-effort "Play it for me" button in the recreational game. Read ACCESSIBILITY.md (3a3d0a7c8c5a97007ce5f91446c4ab5e7c3dee04), diaery/PENTAPI_ACCESSIBILITY.md (2f2cff159a518ac65bdc2bec38b2b794e6944992) and diaery/accessible_actions.hpp (015ad135fc5d86e09439d077a6d0bc83e829ba1d). Preserve R15 and existing accessibility contracts.

Two direct named actions: Reveal one safe block (uses local game answer key, opens exactly one safe block and clears its flag if needed); Play it for me (uses same game answer key, opens every remaining safe block and replaces flags with verified game mines). These are openly assisted outcomes, not inference from clues or manual wins. Only deliberate invocation; no timing, sound, motor-speed, multiple activations or mandatory confirmation. Terminal boards HOLD; explicit new game/retry belongs to UI. Record before/after board, opened count, removed/added flags and phase; do not silently erase previous progress. No new external inputs, generalized solver, operational or physical use.

UX contract for the chat demonstration and future native frontend: prominent full-width named controls, no required gestures, untimed play, large targets, readable tile state and clue text rather than color alone, textual completion, retain layer selection and independent manual mode. Return to primary controls without extra back navigation. Assisted completion is equally valid recreational completion. No medical disclosure required. Native header provides action labels, status and state transition only, not Win32 controls, keyboard focus or accessibility certification. Actual keyboard/screen-reader/switch/eye-control, contrast and magnification qualification remain NOT_TESTED. Existing R15 CTest name is historically mislabeled; new isolated R16 registration uses its own correct name without rewriting R15.

Native tests authored for all 510 nonempty proper nine-cell layouts, repeated single actions, full assist, incorrect flag correction, terminal/invalid rejection, current 27-cell game fixture. MSVC C++20 compile/link/CTest NOT_TESTED. No new dependency, no heap, aggregate admission and independent PENCE pending. Original lots, R30 and LOT41 unchanged.
