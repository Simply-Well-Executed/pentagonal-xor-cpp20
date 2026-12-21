# AIRGAP R16 routing audit
SPDX-License-Identifier: 0BSD

Baseline 260d4a476f0fdb873cf4e40f1ab836bb53a176c5: GitHub recursive tree returned 1791 C/C++ source/header paths, not truncated. Preserve AIRGAP_AUDIT_R10.md.

Source-level scoped observations from inspected R14/R15/R16 headers:
- R14 calculate -> domains -> calci -> calcu -> output.
- R15 calculate -> R14 calculate -> oracle -> output.
- R15 select -> R15 calculate -> rational comparison.
- R14 evaporative -> domains -> R13 cycle -> calci/calcu -> output.
- R15 persist -> candidate -> domains/oracle -> predecessor observation -> CREATE_NEW -> flush -> readback.
- R16 recover -> linked -> prefix -> candidate digest -> output. Caller must authenticate predecessor observation; no flush acknowledgement inferred.
- R16 boundary -> oracle -> exact comparison; R16 heat -> denominator cancellation.
- Public historical calci/calcu/oracle/heat entry points remain callable. R16 boundary is not mandatory on all earlier paths. No universal AIRGAP enforcement claim.

Repository-wide call-site classification, transitive build/link reachability, bypass qualification and disposition of historical direct routes remain OPEN. Inventory is not a call graph. No legacy source rewritten.
