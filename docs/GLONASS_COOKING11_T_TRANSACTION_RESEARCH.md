<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# T canonical TIME domain and transactional recovery research
User-directed naming revision; predecessor 5d792a42ae1183aee3a2c14bf74f479775a870f5. Canonical namespace GLONASS::COOKING11::T; headers GLONASS_COOKING11_T.hpp, T_GEOMETRY.hpp and T_DOMAIN.hpp. DOMAIN<J::RECORD> type-level specialization names existing types; no new time authority. Historical OZZUS headers redirect to T; old filenames and documents retained for compatibility and provenance. Existing checkpoint bytes, 56/57 seam, clock and geometry equations unchanged. Native NOT_TESTED; no manual dispatch.

## Transactional logging research (2026-12-10)
- Microsoft SQL Server 2012 Internals, chapter 5, public chapter preview: https://www.oreilly.com/library/view/microsoft-sql-server/9780735670174/ch05.html (full chapter not reviewed).
- Microsoft transaction log architecture: https://learn.microsoft.com/en-us/sql/relational-databases/sql-server-transaction-log-architecture-and-management-guide
- Microsoft restore and recovery overview: https://learn.microsoft.com/en-us/sql/relational-databases/backup-restore/restore-and-recovery-overview-sql-server
- Microsoft SAVE TRANSACTION: https://learn.microsoft.com/en-us/sql/t-sql/language-elements/save-transaction-transact-sql
- Paul Randal, checkpoint internals (2009): https://www.sqlskills.com/blogs/paul/how-do-checkpoints-work-and-what-gets-logged/
- Mohan et al., ARIES (1992), publication record: https://research.ibm.com/publications/aries-a-transaction-recovery-method-supporting-fine-granularity-locking-and-partial-rollbacks-using-write-ahead-logging

Distinguish logical event sequence from wall time and seam. Midpoint resembles savepoint, not database checkpoint or commit. WAL ordering, durable log watermark, transaction ID, predecessor sequence, analysis/redo/undo and append-only compensation are candidate design principles; existing T SEEK reconstructs a state but does not implement transaction recovery. No SQL Server dependency or source code imported. No claim of ARIES implementation, ACID, disk durability or performance. Research notes only; future implementation must distinguish volatile log from stable storage and validate repeated recovery, partial writes, missing records and rollback interruptions. Existing 0BSD admission, PENCE and native HOLD remain.
