# PRINTEXAS / JUCHE v1
SPDX-License-Identifier: 0BSD

RELEASE HOLD — native MSVC and CTest evidence not yet obtained.

SOURCE remains caller-owned and unchanged. LAYOUT uses exact integer points, a
restricted rational domain with denominator 1. MIRRORSTAMP reflects x across
the page width and is an involution on valid inputs. RENDER escapes PDF literal
strings and rejects non-printable ASCII. SEAL emits a single US Letter page
using PDF 1.4, uncompressed content and a standard Helvetica font. INDEX uses
actual byte positions and a classic cross-reference table. The serializer
publishes a nonzero byte count only on success. Buffers must be disjoint,
including source storage; partial output on failure is not a valid artifact.

CUSTODY is a host responsibility: preserve source and emitted bytes separately,
record version, input identity, byte length and digest, then independently
validate before durable publication. No cryptographic signing, encryption,
immutable storage or PDF/A compliance is claimed. No RTF conversion is assumed.

Qualification: native MSVC C++20 /O2, exact output comparison across repeated
runs, mirror double-application, literal escaping, rejection of unsupported
characters and insufficient capacity, independent PDF parser check of stream
length, xref offsets and startxref, visual page inspection. No network access
or external conversion service is needed for serialization. Unicode, embedded
fonts, multi-page layout, wrapping, general rational coordinates, vector and
raster extensions, and PRINTEXAS TX/RX wiring are deferred. No real customer
documents or personal information are fixtures.
