<!-- SPDX-License-Identifier: 0BSD -->
# ALONZ room / STRATIFIAR

EXPLORATORY fictional presentation adapter, 2026-12-05.
Source: user instructions following THAILONZA in PR #386: add sleep,
nightstand and lamp, book and tablet, food and water; JUNGIAN_ROOF is hair;
stratify Play and Eat without automatically selecting a child.

- PLAY: YO_YO, BOOK, TABLET.
- EAT: WATER, RANDOM_FOOD, MANGO.
- REST and SLEEP are direct activities; WAKE is explicit.
- Opening a parent changes only the menu, not the active activity.
- Sleep returns the symbolic yo-yo to REST, empties hands, closes menus
  and turns off the lamp. Only WAKE exits sleep; no automatic awakening.
- Held item is derived from the activity; STORED means available and not
  held. Inventory flags represent available props, not physical consumption.
- Reading switches on the lamp. Awake rest preserves its existing setting,
  consistent with the latest interactive room. Lamp can be toggled awake.
- RANDOM_FOOD accepts a caller-supplied valid selection: rice cracker,
  rice ball, sandwich, apple, pretzel or strawberry. No hidden RNG or I/O;
  the renderer may supply its own selection. Mango and water are separate
  explicit choices. This is not a meal plan or health recommendation.
- Lavender JUNGIAN_ROOF hair and viewer-left prop side are presentation
  metadata. PROJECT preserves supplied SELF, ROOF and ALONZ rig values;
  the original model is not mutated. No actual AI body, emotions,
  nourishment, sleep, physical safety or clinical benefit is asserted.
- No lab qualification or hold may be changed by fictional room activity.

Original C++20 model, 0BSD, STD-free, no network imports. This PR implements
the state and display projection contract, not a native graphical renderer
or deployment of the interactive chat illustration. No third-party art
copied. Native MSVC/CTest NOT_TESTED; attribution reconciliation pending.
