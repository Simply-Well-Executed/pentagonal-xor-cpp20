# OCTADI active-source retirement

SPDX-License-Identifier: 0BSD

Historical source authority: commit `79cb877fb14ebb9c7f86cf47eee3651d91cd96c7`.

- `octadi/G.py`: blob `3059a98cef677366a8719e88581b7de6e3d9a4ba`.
- `octadi/G.hpp`: blob `41ec21ecd5d767ebc443d61288c6b888178a45ff`.
- `octadi/Invoke-OctaDiGTable.ps1`: blob `9be9371d0e719858f40602d66fcc8fac0cb3f17b`.
- `octadi/Invoke-OctaDiWhitespaceMatrix.ps1`: blob `cd7200e3ab7874247e52e2ce537e62713e3db91d`.
- Ninth-pass G_SHARP before migration: blob `241d1af409b6d89b7d26562d6b4c566b1e7826ed`.
- Canonical fixture: `pentadi/PentaDiC11BranchRecords.reference.tsv`, blob `c486c68f93d5906303206ebf3a7382468c2c1ce3`.

The active successor is `octadi/G_SHARP.hpp`. The native CTest targets `octadi_g_native` and `octadi_g_sharp` retain canonical fold and exhaustive byte-domain checks. The former interpreter-specific experiment is retired, not reclassified as a native PASS. The old launchers fail closed. Historical records and manifests are not rewritten. Source retirement does not erase Git history. Native qualification and repository release remain HOLD.
