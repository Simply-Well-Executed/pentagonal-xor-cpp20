# OBSERVATION C++20

Status: METHOD. RELEASE=HOLD until native validation.

OBSERVATION standardizes deterministic compile-time replay without taking ownership of a model's meaning.

Protocol:

1. Freeze the input specimen and protocol.
2. Evaluate the observer once to establish a baseline.
3. Replay the same observer on the same frozen input N times.
4. Compare each result using an equality predicate supplied by the observed model.
5. Return a receipt containing requested count, completed count, and stability.
6. Use static_assert when compile-time repeatability is an invariant.

The contract deliberately does not require operator==. Each domain defines which fields constitute observational equality.

Repeatability is not independence, causation, physical validation, or proof of a mathematical theorem. Replaying a deterministic observation 999 times establishes only that the declared invariant is stable for that frozen input and implementation.

Current direct adopters:
- BIG_BANG_THEORY: stellar observation replay.
- SLOPPY_BIG_BANG: JEWELS/NULL 5D replay.
- THE_ORIGINAL_BIG_BANG_MODEL: synchronized twin-eye replay.

Other repository OBSERVE functions retain their current semantics and can adopt this METHOD when a frozen deterministic replay is actually meaningful. This avoids mechanically changing unrelated arithmetic or source-custody rules.

Native MSVC/CTest: NOT_TESTED.
