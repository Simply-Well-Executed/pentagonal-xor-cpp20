# ORTICULA
SPDX-License-Identifier: 0BSD

User-defined designation, 2026-12-14:

ORTICULA = DEKATONGUE × MAGAZINE × BOOK × OBJECT × PARTITION × COMPARTMENT

ORTICULA names the engineering composition, not a replacement for constituent
identities, a new ownership relation, or a qualification receipt.

- DEKATONGUE: remediation, witnesses, regression and partition qualification.
- MAGAZINE: ordered references to BOOK commitments.
- BOOK: ordered compartment metadata and payload commitments.
- OBJECT: canonical catalog, object and revision identity.
- PARTITION: reversible coordinates and exact extent accounting.
- COMPARTMENT: original datum identity and payload commitment.

D07.03A: BOOK_PAYLOAD_WIRE.hpp implements the bounded LE64 manifest
format (schema, count, metadata digest, compartment keys, coordinates,
payload digests). Decode requires supplied BOOK v1 metadata and an
independent BOOK v2 commitment before publishing the reconstructed manifest.
This is not a full payload archive or independent provenance authentication.
MAGAZINE payload manifest serialization is also implemented. Complete metadata serialization, payload-byte storage,
QJECTS accounting, durable persistence and native tests remain outstanding.

## BINDER — current designation (user-directed rename)
BINDER is the ORTICULA canonical serialization and reconstruction interface.
BOOK_PAYLOAD_BINDER.hpp and MAGAZINE_PAYLOAD_BINDER.hpp expose BINDER
namespaces as aliases of the historical WIRE implementations. The historical
headers and schema identifiers remain unchanged for compatibility.
This is a naming change, not a protocol or byte-layout mutation.
New metadata and payload serialization development uses BINDER.

Historical protocols preserved. RELEASE HOLD.
