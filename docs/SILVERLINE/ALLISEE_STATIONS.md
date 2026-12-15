<!-- SPDX-License-Identifier: 0BSD -->
# ALLISEE — 6D FEARYAMID over 11D database
EXPLORATORY implementation candidate / RELEASE HOLD. User-defined face counts are semantic stages, not claims about Euclidean polyhedra. Existing FEARYMID, SUNGMISTAR, IŁI and database protocols are not renamed or replaced. Six faces are views, not six additional database columns.

| Face | Existing axes | Meaning |
|---|---|---|
| QUIS | 0,5 | identity, dynasty |
| NEXUS | 1 | relationship claim |
| VERITAS | 2,6,7 | source, version, transaction |
| TEMPUS | 3,8,9 | observation tick, historical validity |
| LOCUS | 4,10 | address, spatial reference |
| CLOCK | independent seconds, femtoseconds, source | presentation timestamp |

CLOCK uses DAVINCI::OPTIMAL::THAIZARKEEPERS::CLOCK, VALID and ADD, not another clock implementation. Logical femtoseconds are not a measured physical clock. Snapshot identity/revision and time source supplied by caller; verification compares against independently supplied expected values. No changes to canonical rows. No automatic time advance on read.

## Station ledger
| LOT | Station | Batch | Scope | State |
|---|---|---|---|---|
| LOT12 | SL37 | A001 | RELINK using IŁI typed event | candidate committed |
| LOT12 | SL38 | A001 | endpoint identity and direction | candidate committed |
| LOT12 | SL39 | A002 | source-specific alternatives and event-to-catalog adapter | OPEN |
| LOT13 | SL40 | A001 | SHORTCUT scoped reference descriptor | candidate committed |
| LOT13 | SL41 | A003 | locator resolution and generation custody | OPEN |
| LOT13 | SL42 | A003 | transaction/session lifetime and invalidation | OPEN |
| LOT14 | SL43 | A001 | BLOB_TYPER descriptor, exact length and capacity | candidate committed |
| LOT14 | SL44 | A001 | missing/null/empty distinction | candidate committed |
| LOT14 | SL45 | A001 | six-face frame and existing CLOCK | candidate committed |
| LOT15 | SL46 | A004 | BOOLEANSTAR five P plus two Q witness admission | candidate committed |
| LOT15 | SL47 | A004 | QUAERO exact range read and RESPONDEO byte comparison | candidate committed |
| LOT15 | SL48 | A004 | SUNGMISTAR reversible binary representation | candidate committed |
| LOT16 | SL49 | A005 | binary expression operations: concatenation, substring, overlay, trim, position | OPEN |
| LOT16 | SL50 | A006 | durable event journal and recovery, scoped locator lifetime | OPEN |
| LOT16 | SL51 | A007 | independent fixtures, native receipts, performance, render qualification | HOLD |

## Batch custody
A001 shared/ALLISEE.hpp commit e269e6fde097fba62e1acf3b9eb06bcedaae0849; base 175347b852427434658774984d1cee9824a87fae. A004 shared/ALLISEE_BLOB.hpp commit 83f2d773d1f29364040c728f76855014b51e69c1; tests/ALLISEE_test.cpp commit 05870e8bc49290d38dbc5bd094e7e48406c3881d. Fixtures authored, not executed. A002/A003/A005/A006/A007 reserved, not completed. SL18 remains deferred. LOT06 batch 011 and LOT07–11 inherited work remain outstanding.

## Source boundaries
ISO/IEC 9075-2:1999 SQL/Foundation, supplied September 1999 edition, printed pp.20–21 (§4.3), 69–70 (§4.26.4), 124 (§6.1), 172–173 (§6.18). Consulted relevant excerpts, not full 1147-page text. Binary strings use octets independently of character collation, with bounded length and empty values; locators are separate session objects with lifecycle rules. Local read API intentionally uses zero-based exact ranges, not SQL's one-based substring semantics. No claim of SQL conformance. Original code and notes only, 0BSD; no standard text or PDF redistributed.

## Limits
Bounded in-memory payload up to 8192 octets per object, no disk writes, network, actual SQL engine or external dependencies added. Witnesses are caller-supplied; Boolean admission is not authentication. BLOB_VIEW caller must supply live storage covering length; output buffers must be valid for capacity. SHORTCUT is a descriptor only, not a resolver or authorization token. Frame holds canonical row for exact verification; no rendering engine or lossless reconstruction from display alone claimed. No concurrency, durable storage or benchmark results. Native MSVC/CMake 3.30.0 lane only; no execution or workflow dispatch. Preserve main and frozen PR heads.
