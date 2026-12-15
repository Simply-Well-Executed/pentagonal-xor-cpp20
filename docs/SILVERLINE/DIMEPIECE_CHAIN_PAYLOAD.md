# DIMEPIECE historical payload review
SPDX-License-Identifier: 0BSD

Baseline 98de5ca783abcaff876862da135621c0d365cd9e.
Reuse complete genesis-to-tip metadata verification. Rehash every supplied
historical payload against the recorded extent and digest. Missing views
or missing independent tip retain HOLD; known contradictory payloads are
not masked by earlier missing payloads. Checked cumulative byte count.
Output only on complete agreement. Caller supplies stable borrowed bytes.
No trusted timestamp, disk-origin authentication or durable publication.
Synthetic regression only; no native execution evidence. RELEASE HOLD.
