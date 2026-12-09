# AERODYNE_THROWING_239 / successor precision protocol

SPDX-License-Identifier: 0BSD

Source baseline: PR #414 `60839b229ed6c78e6242b5669a53485666cbde72`. AERODYNAMIX observation topology blob `529a84747d0f7e080472eac2ba56589d1b229787`; FINITE_LOVE blob `7b3343459708222737ecba4ef4f77c9c7f555e1c`; KINGCHARLES VARIANCE_239 blob `1d78ea9f47604080f63fd5f42acc507100d59e35`. The existing nine-stage protocol remains unchanged. Successor extends exact fractions (16^n-1)/16^n through n=12; TORPEZ and TOPAZ share checkpoint 4. Proposed labels 10 DECAZ, 11 UNDECAZ, 12 DODECAZ are exploratory. GEOMETRY<N> provides coordinate storage only, not a physical 12-dimensional dynamics law.

Physical reference uses SI units, gravity and quadratic wind-relative drag: a = a_applied + g - rho Cd A |v-w| (v-w)/(2m). Applied acceleration must stop at release. STEP uses frozen acceleration over each bounded interval, approximate binary64, no exact trajectory or convergence claim. Default area, mass and drag coefficient are illustrative, not measured apple properties. No collision or ground-event handling in native STEP; caller owns stopping policy. No targeting, flight control or physical certification. VARIANCE_239 higher-order moment estimator is preserved separately: no validated physical relationship or runtime coupling asserted.

Native CTest aerodyne_throwing_239 registered in opt-in FRESH qualification. Regression includes 1–12 coordinate storage, exact fraction invariants, vacuum constant acceleration, drag sign, wind-relative zero horizontal drag and invalid mass. Native compilation/runtime and physical observation calibration remain HOLD. Network no-bypass policy unchanged; mutable personal feature flags are not network access or consent.
