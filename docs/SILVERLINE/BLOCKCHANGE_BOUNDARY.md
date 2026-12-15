# BLOCKCHANGE boundary regression
SPDX-License-Identifier: 0BSD

Baseline 166478412e286a824f5fea3b70a73971a8619e15.
Fixed 4 GiB / 4096 bytes. New independent fixture covers the last legal
page, first illegal page, maximum packed frame, single-bit changes at
each of 144 journal byte positions, orphan commit reservation, unavailable
block and corrupted padding. Existing fixtures remain unchanged.
Registration adds two repeatability entries, not passing receipts.
Native Windows MSVC and CTest execution, hierarchy roundtrip and
power-loss qualification remain outstanding. RELEASE HOLD.
