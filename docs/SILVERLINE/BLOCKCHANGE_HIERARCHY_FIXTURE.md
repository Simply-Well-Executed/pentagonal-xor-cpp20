# BLOCKCHANGE hierarchy round-trip fixture
SPDX-License-Identifier: 0BSD

Baseline 1d26d19d5b356e7b675aac768263e5ed02b5cf6e.
Two BOOKs of two compartments each, one MAGAZINE; equal datum IDs in
different BOOK objects retain distinct full keys. Synthetic separately
retained v1/v2 seals, metadata and manifest serialization, BOOK archive
round-trip and BLOCKCHANGE unpage, missing seal and wrong object rejection,
corrupted payload rejection, four canonical journal observations, QJECTS
conservation and exact BANKED/BACKCAP subtotal. LEVEL::NONE deliberately
exercises payload commitment without claiming timestamp or DIMEPIECE
qualification. Subtotal excludes MAGAZINE metadata and external seals;
reserved bytes measure page allocation, not disk usage. Fixed 4 GiB /
4096 bytes unchanged. No filesystem writes. Native MSVC/CTest results
outstanding; no independent authentication or durability claim.
RELEASE HOLD.
