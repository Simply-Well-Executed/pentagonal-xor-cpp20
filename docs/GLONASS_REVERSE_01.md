<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS reverse 01: STATE_SAVE
User identified the recovered keys as a state-saving system and corrected the architectural reference to OpenTofu. Independent 0BSD implementation inspired by public documentation, not copied source and not compatible with terraform.tfstate.
References: https://opentofu.org/docs/language/settings/backends/local/ ; https://opentofu.org/docs/language/state/locking/ ; https://opentofu.org/docs/cli/commands/state/push/ ; https://opentofu.org/docs/v1.7/language/state/backends/ .
## Flat-file protocol v1
Canonical ASCII decimal lines terminated by LF. Fixed order: version, lineage, serial, logical step, partition; nine channel records each containing ID, raw coordinate, baseline, scale; variance numerator; FNV-1a checksum over all preceding bytes. No native struct dumps or floating-point rounding. Capacity 2048 bytes. Decoder rejects malformed numbers, leading zeros, negative zero, truncation, trailing data, invalid domains, duplicate channel IDs, variance discrepancy and checksum discrepancy. Re-encoding produces the same bytes. Checksum detects accidental corruption only, not adversarial modifications.
## Reconciliation
Reuse MASKGASGASGAS normalization and JEWLIESTLONSTAR DORSEL. For synthetic values 1..9 with partition 8+1: left 336, right 0, cross 204, whole 540. Variance alone cannot establish identity. Source channel records are authoritative. Default conjunction TRUE; complete and valid are independent.
## Save admission
Logical caller-supplied lock receipt binds lineage, owner and current serial. Reject missing lock, foreign lineage, stale serial or generation gap. Strict consecutive serial policy is a project choice, not a claim about OpenTofu behavior. No force overwrite. This is an admission predicate, not an OS lock or a durable commit.
## Explicit incomplete audit
Native filesystem read/write, exclusive system lock, temporary-file flush and atomic publication, crash recovery, full-world state (ACTOR, environment, sky, REACTOR, wardrobe and continuity), cryptographic integrity and schema migration remain unimplemented. MSVC/CTest not executed; static_assert fixtures authored only. Transitive dependency policy and independent rights review pending. No main change, merge or deletion. Reverse traversal 11 through 01 visited; next route forward 01 through 11.
