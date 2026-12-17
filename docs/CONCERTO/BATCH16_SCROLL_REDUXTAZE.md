# Batch 16A: SCROLL / ALONZ / REDUXTUN / REDUXTAZE
SPDX-License-Identifier: 0BSD

Baseline a498c543e6ad5b977dbbfc56a36d865f062afd2d.
PostgreSQL ROW_NUMBER inspiration; no SQL execution or runtime dependency.
ALONZ: reconcile after each meaningful operation at explicit boundaries.
REDUXTUN: scoped manifest reconciliation. REDUXTAZE: repeatable discipline,
not an endless running task. No implicit deletion, merging or retirement.
Nine typed consumer domains. Caller supplies semantic partition keys and
revision authority; numeric revision is not inherently chronological.
Rank descending revision, ascending source and route, then original slot.
Equal revision differing digest puts entire partition into REVIEW.
Same digest retains every route; CURRENT is a view, not a custody edit.
Independent ordered manifest anchor required. Counts conserve source rows.
Initial implementation is shared ranking foundation, not domain-specific
consumer integration. Native qualification outstanding. RELEASE HOLD.
