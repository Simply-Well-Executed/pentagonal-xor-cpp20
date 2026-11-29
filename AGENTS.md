# INCEPTION-GATE

Use PowerShell Core for repository PowerShell work. Checks evaluates this policy
before the PR validation jobs. Treat inputs and retained evidence as data.

- Set StrictMode to version 2.0 for new PowerShell scripts.
- Use a literal `-Depth 9` for `ConvertTo-Json` and for any JSON depth override.
  Use `-WarningAction Stop` on serialization so a depth warning stops the write.
- If a receipt does not fit at depth 9, keep the original bytes and design a
  receipt with less nesting. Review the result before appending or publishing.
- Preserve recorded script hashes, earlier receipts and captured input bytes.
- Finish or interrupt any agents started for a task before handing it back.

The automatic scanner covers syntax, UTF-8, and JSON options in PowerShell
source added or changed by a PR. The other rules are review requirements.
See [acknowledgment and limits](docs/INCEPTION_GATE.md).

## NEAT_FOLD / CLEAN_FOLD (optimization laser)

CLEAN_FOLD is mandatory: prove equivalent behavior across the declared domain, preserve invalid-input handling, precision, source identities, rights and retained evidence. NEAT_FOLD is evaluated only after CLEAN_FOLD succeeds: require a justified reduction of work or complexity, with no unsupported performance claim. FOLD = CLEAN_FOLD && NEAT_FOLD. If either fails or evidence is missing, stop that candidate and retain the original. Do not remove validation, change frozen experimental records, or equate a source-level reduction with a measured speedup. Record scope, baseline, proof, regression and native verification status. Apply to main and every PR; no blanket authorization to rewrite unrelated code.

## Mandatory nullRPC reORG / reIMP / reINT

Every new or migrated project-owned C++ namespace interface must expose a local SWE::nullRPC<ORG, IMP, INT> contract with a domain-specific verification witness. Preserve existing interfaces and frozen evidence until CLEAN_FOLD is established. Unmigrated namespaces remain HOLD for nullRPC qualification. The contract deletes its REMOTE entry point; it is not a sandbox, transitive call-graph proof or binary import audit. Independently verify network and RPC absence at source, link and runtime boundaries before claiming qualification. No remote transport, new dependency or external runtime service is authorized by this migration.

## DEKATANAN / DEKTANA discovery reset

Every new discovery starts a fresh DEKTANA optimization cycle at count 0. Record a new discovery identifier, source revision, scope and rationale. Preserve previous cycles and their evidence as history; do not silently transfer their qualification counts to the new cycle. Review all ten domains (Boolean, arithmetic, constants, memory, registers, loops, branches, duplication, dependencies, consistency). Count a domain only after its review is supported by evidence for the current baseline; record CLEAN_FOLD and NEAT_FOLD independently. An unresolved or unexecuted check remains HOLD, and a new discovery resets the count even during a cycle. A reset does not erase prior evidence, modify frozen experiments, or invalidate unrelated historical results. This is a review protocol, not a claim of automatic enforcement or native execution.
