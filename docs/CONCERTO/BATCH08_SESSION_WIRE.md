# Batch 08: SESSION transport materialization
SPDX-License-Identifier: 0BSD

Baseline 57bdf85c7b6f4dad7670244e731b903f11bcf147.
Canonical transport is existing catalog bytes followed by ordered SALMON
sidecar bytes. No new wire schema. Independent catalog commitment binds
all sidecar digests. Decode verifies both components before publishing
descriptors or SALMON. Caller owns immutable input and disjoint output;
encode capacity may exceed written extent but decode demands exact extent.
Fixed template decode scratch up to 4096 descriptors needs native stack
qualification. No allocations, network sockets or persistence.

Transport extent = 16 + 64*n + sum(sidecar extents).
SOCKETING remains the DOGMA account, including BANKED/BACKCAP overhead
and declared external payload; transport bytes alone are not that archive.
One temporal frame: 80+160=240 transport bytes; SOCKETING with 100 external
payload bytes = 844. Regression includes every-byte corruption, missing
anchor, short capacity, trailing/truncated bytes and output preservation.
No native MSVC/CTest receipts. Domain authorization and Batch 09 D07
physical attachment remain separate. RELEASE HOLD.
