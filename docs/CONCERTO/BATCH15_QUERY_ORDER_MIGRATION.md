# Batch 15: QUERY / ORDER / INDEX / MIGRATION
SPDX-License-Identifier: 0BSD

Baseline 64063518cdb9bb018e965464e500e103e6c79ad2.
Authenticated MPEGp lookup distinguishes absent registered partition from
missing anchor. Binary lookup follows existing canonical partition order.
SESSION temporal ordering is a derived stable view scoped by exact basis
and role; excludes absent times, retains source slot and BINDER link.
No mutation of source stream, no inference of cross-clock chronology.
Caller-owned bounded output, local scratch up to 4096 rows; native stack
qualification remains outstanding. Outer domain projection not validated.
Migration v1 proposes a new root revision with identical index digest,
not schema conversion, durable migration or actual transaction commit.
Prior root remains unchanged; REEL_TIME admission is separate.
Synthetic regression covers lookup, absence, missing anchor, stable ties,
role filter, revision overflow and corruption. No native execution.
RELEASE HOLD.
