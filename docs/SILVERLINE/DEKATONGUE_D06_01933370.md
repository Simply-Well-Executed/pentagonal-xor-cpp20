# DEKATONGUE D06.03 — pinned tool admission
SPDX-License-Identifier: 0BSD

Observed PR #451 HEAD: 0193337003a859d803dde11b49e7a99239a836fb
LADDERDI push run: 49432888216 (completed, failure).

| Lane | Job | Diagnostic |
|---|---:|---|
| HeptaDi | 152162246430 | pinned_tool_version_required |
| OctaDi | 152162246334 | pinned_tool_version_required |
| EnneaDi | 152162246009 | pinned_tool_version_required |
| DecaDi | 152162247629 | pinned_tool_version_required |
| HenDecaDi | 152162246315 | pinned_tool_version_required |
| DoDecaDi | 152162246681 | pinned_tool_version_required |
| TriDecaDi | 152162246367 | pinned_tool_version_required |

NonaDi job 152162246646 and UnDecaDi job 152162246375 reported
workflow success; neither establishes full policy qualification.
All seven failed lanes expose the matching SOURCE_SHA claim.
The diagnostics establish a common preflight failure, not a compiler or
CTest failure. Actual installed tool versions were not exposed.

## Remediation
Preserve exact CMake and CTest 3.30.0 pins. Provision an authenticated
local tool distribution before native qualification. No live download,
PATH fallback, relaxed version comparison or automatic release.
Record tool identity, version, executable digests, package provenance,
MSVC and SDK identity, and independently verified checkout identity.
HEXADI archive provisioning remains separate.

RELEASE HOLD.
