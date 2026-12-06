# UZUMAKI VARIANT, THREADED, GLINTING and TREELINE

**Status: EXPLORATORY / LAB / RELEASE=HOLD**

This note distills the 2026-12-04 geometry thread without replacing established repository definitions.

## Geometry custody

The working spiral is the Archimedean form `r(theta)=a+b*theta`. Project-local `thetaTAN`, `thetan`, `thett`, and `bobbafett` are aliases for the angular parameter. They do not redefine the standard trigonometric tangent.

Each local spiral tangent is stored as a direction `(dx,dy)`. Only when `dx != 0` is the finite slope-intercept form `y=m*x+b_line` admitted. A vertical tangent therefore remains valid geometry but is not falsely squeezed into a finite `m`.

The equilateral exploration contributed one transitive equal-length invariant. Extending from three equal sides to four preserves a shared length only after the old 60-degree angular partition is surrendered and a 90-degree square turning rule is separately imposed. Equal length does not mean identical segment.

The author-supplied canonical X/Z traversal used to constrain/solve Y is preserved verbatim:

`L0 — L1 — L3 — L4 — L5 — L6 — L8 — L2 — L9`

BiDi reverses the route without renaming any `Li`:

`L9 — L2 — L8 — L6 — L5 — L4 — L3 — L1 — L0`

A second reversal restores the original route. The dash is traversal notation; equivalence remains a separate invariant.

## VARIANT SIGMA through sliding scalar

`VARIANT_SIGMA` sums explicitly supplied local tangent-line witnesses after applying a signed sliding scalar. It is a variation/aggregate model, **not statistical variance**, and it does not assert that an entire spiral is one straight line. Trigonometric witnesses are caller-supplied rationals because exact generic sine/cosine values cannot be represented by pretending they are ordinary finite integers.

## THREADED and GLINTING

`THREADED` tags one scalar orientation reversal as `-1`. This is a project-local diagnostic, not a theorem that scalar arithmetic is inherently negative.

`GLINTING` may look ahead and predict the restored `+1`. Prediction is not proof. Independent double-BiDi restoration must still recover the original route before the positive witness is considered proven.

The earlier construction was explicitly corrected by the author: it is **THREADED**, not **CROSS_THREAD**. Therefore `CROSS_THREAD` remains reserved and unimplemented.

## TREELINE grows FORWARDS

Wikipedia defines the tree line as the edge of habitat at which trees are capable of growing and beyond which they cannot. It can be sharp or gradual, and tree growth near it may become sparse, shorter or deformed as environmental limits are approached.

That makes TREELINE a better contract than the earlier TERARIUM exponential surrogate. The previous Taylor-series `exp(rate*time)` growth law is retired from this model rather than relabeled.

TREELINE therefore records a supplied position relative to a supplied growth-capability limit:

- `inside`: forward tree growth is permitted by this boundary model.
- `boundary`: still at the capability edge.
- `beyond`: growth is not permitted by this boundary model.

This is a capability gate, not a biological growth-rate equation. Actual trees have primary vertical growth associated with apical meristems and secondary radial growth through cambium, and growth can occur in active periods separated by dormancy. Those processes require their own evidence and are not fabricated here.

The existing `shared/alonz_acorn_tree.hpp` remains authoritative for established ALONZ ACORN→TREE byte custody. TREELINE answers only whether a supplied state is within the modeled growth-capable zone. It does not rename or replace ALONZ.

## Existing repository relations

* `shared/toolong.hpp` and `shared/toolong_ratio.hpp` remain the authority for arbitrary-precision exact integer/rational arithmetic.
* `shared/xdr_rdx_fold_tork.hpp` already demonstrates the independent identity-preserving BiDi involution.
* `shared/GLINT13D.hpp` remains a distinct bounded membership/reversible-route model. GLINTING here is a prediction role learned in this conversation, not a silent redefinition of GLINT13D.
* `shared/alonz_acorn_tree.hpp` remains the CURRENT ALONZ ACORN→TREE definition.

No native MSVC/CTest run is claimed by this PR. Compile-time assertions in the new header are source-level witnesses pending native qualification.
