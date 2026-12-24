<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# R37: AEREATH town / SLING ENGINE2D3D
SPDX-License-Identifier: 0BSD
RELEASE HOLD. PR454 draft milletstoned/application-r01. Initial verified HEAD 2b7baa33d2aaac4e1930d8859f2aa82ae4dcfd0e, metadata 2026-12-24T12:10:35+00:00. Parent PR metadata 2026-12-24T12:19:56+00:00 UTC ZULU, not execution time.
R37 additive decorative town derived from frozen R36 exact blob c2a41f020f0734fd9931c02bf7957e0ac37ef281. Preserve historical garden files, HAZARD, CALCI Y/XZ, T/TT, 432-cell reference lattice, Z-CLIP opaque fragment depth buffer, sun/star, five plant stages. No separate game repo established. Local inline JS presentation only; no native core changes, real-world construction approval, physical or vehicle model.
Town plan 60x44=2640 normalized cells: 12 residential parcels of 64 cells, four per district. X FLATS 16 buildings on four cross-garden parcels, Y HOUSES four buildings, Z MANSIONS four buildings. Civic library, market and community hall add three footprints on distinct plaza land. Total 27 footprints; no claim regarding dwelling capacity. Flats/mansions each use 16 of 64 parcel cells; houses 24 of 64. Counts: 272 planned building, 544 private garden, 480 public park, 360 street, 552 walk, 432 plaza. Green space 1024/2640. All six categories disjoint and complete. One-cell minimum parcel setback; normalized game units, not municipal compliance. Twelve parcel tree positions and 24 park trees, up to eight flowers. Construction controls reveal phases 0/16/20/24/27; unbuilt sites remain planned footprint cells, not reclassified park; phase and plant growth independent. Civic roof caps in 3D. Camera projection scaled to fit the town, Z-CLIP unchanged; adjacency tint not physical lighting. Starting default mature completed town, 3D, yaw35, sky on, grid off. User can clear construction and build each district manually.
Actual extracted source JS execution in connector runtime: integrity=true, zoned=true, depthFixture=true; counts enumerated before write; 12 parcel tree positions confirmed. Mock DOM draw, stage4 phase4 grid off, actual triangle submission reversed and compared color/depth at 275200 pixels each:
| yaw | triangles | visible pixels | reverse mismatches |
|---:|---:|---:|---:|
|0|6466|77142|0|
|35|6466|76614|0|
|90|6466|72085|0|
|180|6466|75870|0|
|270|6466|72097|0|
Actual 2D mock draws count phases 0,16,20,24,27. This is same-algorithm comparison, not independent renderer or browser execution. Authored 800-view local browser check (5 construction phases x4 yaws x5 growth stages x2 modes x2 sky x2 grid); NOT_TESTED; canvas publication, visual quality, independent verification and native MSVC/CTest pending. No new external research or toolchains. PENCE and aggregate 4GiB gate outstanding.
Source initial b82c4f8f1315dc37456f9d82bcfc2541d5f2be88 blob ef03f8723b517b7caa510a87e48d137a10183353; refinement and tested final source 019c9ae4ece5b14f6a36128508f42342b4c7cd2f blob f13f59d30fb1e304bbdc9dfc69ccd2ed8e326908. Preserve GOLDENLOCK 68%, CINCH 5/3 and SIGMA 255 as separate exploratory parameter (not physiological or renderer alpha definition), CRADLE 0/6, HYPERNION 81, LOT41–44 and PR453. No release approval.
