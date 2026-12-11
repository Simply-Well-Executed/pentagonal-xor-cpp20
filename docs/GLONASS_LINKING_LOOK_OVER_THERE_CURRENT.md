# LINKING × LOOK_OVER_THERE CURRENT R02
SPDX-License-Identifier: 0BSD (original methodology).
User-selected naming revision; EXPLORATORY; legal naming preflight HOLD; native MSVC NOT_TESTED; RELEASE HOLD.
PR #444; parent 819a8d709a5e895f176c6c3f8c4ab8ef0a3b23f6; adapter shared/GLONASS_LOOK_OVER_THERE_R02.hpp at 2b0182a7c1633f5181dddc34620ad4bd2e273904, blob fd6a6a6f9ae2d8595ba8abd1adee9af69e35af8a.
## Explicit delta
CURRENT name LOOK_OVER_THERE replaces FUDGEMEAL WAL as active designation in LINKING custody integration. Source: explicit user rename and additive integration authorization. Historical designation RETIRED, not erased. Scope only WAL admission, not FUDGEMEAL midpoint wrapper or other independent components. Naming revision 2 is separate from transaction, custody and wire protocols. No behavior change.
## Current API
Include shared/GLONASS_LOOK_OVER_THERE_R02.hpp. GLONASS::COOKING11::T::LOOK_OVER_THERE is a namespace alias to the frozen WAL contract. GLONASS::LINKING_LOOK_OVER_THERE is the current LINKING consumer facade; admit, BINDING, REPORT and STATUS refer to original LINKING_WAL implementation and types, without duplication. Current name returned by current(); historical(1) explicitly retrieves retired display designation. Frozen underlying identifiers remain valid for historical source and compatibility. New consumers should use current facade. No runtime-wide caller migration or exhaustive branch-wide search claimed.
## Invariants
LINKING U+0142 and PRECISION12 unchanged. MEMORYGON reversible custody, FUDGEMEAL wrapper, REEL_TIME recovery, SUPERPINE midpoint, THAIZARKEEPERS logical acknowledgement unchanged. Required LSN remains intent tail+1. HOLD/REJECTED/MODEL_READY behavior unchanged. Native write permission false; native persistence NATIVE_IO_NOT_IMPLEMENTED. External full-payload binding and receipt authentication remain pending. No new durability or general transaction claim.
## Provenance
Frozen shared/GLONASS_LINKING_WAL_R01.hpp blob e3a62f65846f93334dd0c4a96b507d3cd15c9b93; docs/GLONASS_LINKING_WAL_R01.md blob 23f43564e4c35a0bf8f7cb363b8396d9f9d76296; shared/GLONASS_COOKING11_T_FUDGEMEAL_WAL.hpp blob eff6086c82f156a4bd6ad0be94d8dc7507ec4fb9; recovery coordinator fc7efb55a5aa765d9b426e258caa26950c7d300e; LINKING custody 0d8a7ea2d61d13e8f5fc49eb260aa1b752def4b9. Historical records remain authoritative for original protocol, CURRENT R02 for name only.
## Qualification
Callable fixture authored for current/retired name, revision, function identity, native persistence and release guards. Not compiled or executed. No build registration, native I/O, manual workflow dispatch, merge or main modification. Automatic CI not assessed. Legal naming clearance pending. Failure never becomes policy. Chosen, never assumed.
