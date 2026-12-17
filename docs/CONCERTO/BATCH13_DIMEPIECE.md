# Batch 13: DIMEPIECE historical diagnostic custody
SPDX-License-Identifier: 0BSD

Baseline 1067b326a27e36c1243bd85c8230ee5f4f28e83b.
Materialize a 192-byte diagnostic payload: twelve LE64 words and three
SHA256 digests (journal bytes, origin root, terminal root). Recompute
PAGEFILE receipt against retained journal and independent receipt before
materialization. Existing DIMEPIECE record and chain schemas unchanged.
Inspect complete chain and every historical payload using existing
DIMEPIECE_CHAIN_PAYLOAD, then bind selected VERIFY record to diagnostic
payload and source/revision/transaction. Inspection expects a frame
previously materialized against actual journal; not a substitute for it.
Actor, time, calibration and custody references are caller supplied.
Synthetic fixture uses a one-record chain, missing anchors, unavailable
payload and every-byte mutation. No authenticated actors, trusted time,
physical persistence, native execution or release qualification.
SOUP/OIF/NTZ remain separate exploratory station. RELEASE HOLD.
