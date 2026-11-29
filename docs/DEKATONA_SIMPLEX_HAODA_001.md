# DEKATONA SIMPLEX / HAODA review

Scope: PR 338. Baseline eab65d9de87d5cd5138feb9b0e03c9d725ce893e. Retained experimental records unchanged.

SIMPLEX uses one 12-bit RAW with reversible 64^2, 16^3 and 8^4 coordinate views. It is not a compression codec or physical cache placement guarantee. The 4096-position boundary is a per-block constraint, not a total input ceiling. Rejected coordinate operations preserve output.

Native test simplex_encoder_exhaustive registers 12288 round trips and 16793604 bounded-range combinations, plus invalid inputs. Native execution is unverified.

HAODA reuses the forward QAIE product while independently constructing the reverse EAIQ product. Source-level cell products decrease from 75 to 50; no measured speed claim. An independent abstract ternary model enumerated 59049 pole combinations with zero discrepancies in transpose symmetry and aggregate evidence classification. This is not native C++ execution.

CLEAN_FOLD: abstract algebraic evidence obtained; native regression pending.
NEAT_FOLD: one redundant product removed; native measurement pending.
nullRPC is a local interface contract, not an operating system sandbox.
CI: no pull-request workflow runs returned for the reviewed head. Release HOLD.

Ten-pass review: Boolean, arithmetic, constants, memory, registers, loops, branches, duplication, dependencies, consistency. Scope is SIMPLEX and HAODA; not a repository-wide qualification. No new external dependency or network runtime.
