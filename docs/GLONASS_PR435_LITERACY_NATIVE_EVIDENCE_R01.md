<!-- SPDX-License-Identifier: 0BSD -->
# PR435 LITERACY and TEXTILE native evidence R01
Frozen PR435 head a2d1edfab10b58e4b699543e425781043e227985. Separate evidence branch only. No workflow, source, gate or CMake modifications. Date of observed runs 2026-12-10 UTC.
## Source binding
Push run 48596317874 job 149332531435: SOURCE_SHA=a2d1edfab10b58e4b699543e425781043e227985.
Pull request run 48596330344 job 149330803984: PR_PARITY|LIVE_PR_HEAD|PR=435|HEAD=a2d1edfab10b58e4b699543e425781043e227985|TESTED_GIT_EVENT_COMMIT=c38cd633056fd61d5b2788a4fb6711825cfe7f34.
MSVC compiler identification 19.52.37029.0 on both runs. Release executable link outputs observed. Run attempts not independently retrieved; binary hashes and original binary artifacts unavailable. These are two build observations from different source commits, not proof of reproducible binary identity.
## Preserved log excerpts (runner absolute output paths omitted)
2026-12-10T16:47:48.6831128Z GLONASS_LITERACY_TEXTILE_test.vcxproj -> Release/GLONASS_LITERACY_TEXTILE_test.exe
2026-12-10T16:47:49.3399794Z GLONASS_LITERACY_test.vcxproj -> Release/GLONASS_LITERACY_test.exe
2026-12-10T16:45:40.9550481Z GLONASS_LITERACY_TEXTILE_test.vcxproj -> Release/GLONASS_LITERACY_TEXTILE_test.exe
2026-12-10T16:45:41.5979494Z GLONASS_LITERACY_test.vcxproj -> Release/GLONASS_LITERACY_test.exe
Original logs:
https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/48596317874/job/149332531435
https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/actions/runs/48596330344/job/149330803984
## Independent source comparison
Both exact commits fetched separately; equal Git blob identities for all six inspected paths:
shared/GLONASS_LITERACY.hpp be2f8d70ed6807aa41f503462b8f96944bb6086f
shared/GLONASS_LITERACY_CONCISE_UNICODE.hpp 8dc7ce4a06a86a35928bf222503e913809935d97
shared/GLONASS_LITERACY_TEXTILE.hpp 10e8c856c7f0243893f3af2bc485b661b442d657
tests/GLONASS_LITERACY_test.cpp b96903b1c3a10703f3c12b0181ce63b6b788aaca
tests/GLONASS_LITERACY_TEXTILE_test.cpp 94a20bc8cbd3194ca017904a348eb4c18a050807
CMakeLists.txt 3e9385b5932ed2ff70dccd3da79ad468e648b166
This is selected-file equality, not full-tree or transitive dependency equality.
## Runtime obligations
GLONASS_LITERACY_test_pass01 HOLD
GLONASS_LITERACY_test_pass02 HOLD
GLONASS_LITERACY_TEXTILE_test_pass01 HOLD
GLONASS_LITERACY_TEXTILE_test_pass02 HOLD
No named runtime receipt in either PR-PARITY log or REELNATIVE job 149330275725. No published artifacts returned for those three runs. The unrelated EXCITED four CTest successes excluded. Both PR-PARITY jobs fail root build, interpreter airgap, TRIFORCE and EXCITE gates. Shared terminal receipt SHA256 e4d528b30e104a84844282f14465fb23c7b61121ee6e1408c09658d055753deb is a gate receipt, not executable hash.
## Qualification protocol
Retain mandatory repository policy and all existing gates; do not skip or disable failures, run prohibited tools, or relabel a subset success as repository success. On an authorized native MSVC Windows environment with the exact source and approved dependencies, targeted build and CTest selection may supply component-only evidence if allowed by maintainers; otherwise repair shared blockers and use existing full native path. Required named receipts, binary SHA256, compiler, configuration, source SHA, run/job/attempt, exit status and timestamps for each pass. No independent execution available in current chat; no actual runtime result claimed. No manual dispatch or rerun. Release remains unqualified.
