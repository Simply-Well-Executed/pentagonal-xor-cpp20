<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# GLONASS-062: PRINTEXAS TX-first routing

Status: architecture draft; native MSVC NOT_TESTED. Baseline 9d72f711cbb3ff33f2d5304009de9868bc43d5fb.

TX means digital document to printable representation and printer output. RX means acquisition and reconstruction, optionally packaged as PDF. ALONZ is an audit stage, not the physical output destination.

- TX PDF: interpret, rasterize, separate CMY, BYLIGHT encode, printer output, ALONZ.
- TX raster: separate CMY, BYLIGHT encode, printer output, ALONZ.
- RX PDF: acquire, BYLIGHT decode, reconstruct, package PDF, ALONZ.
- RX raster: acquire, BYLIGHT decode, reconstruct, ALONZ.

PDF is optional; general PDF includes text, vector graphics, fonts and images. Rasterization does not preserve original document bytes or semantics. Retain original PDF independently when exact recovery is required. Digital CMY complements are reversible, unlike physical ink or scanning.

The separate shared/PRINTEXAS_PDF_ROUTING.hpp header preserves the existing PRINTEXAS publication-guide records. Routes are declarative, not implemented PDF codecs or hardware drivers. Existing BYLIGHT, DREAM_RESUMABLE and TORIX contracts are integration targets, not connected runtime paths. No imported renderer or third-party code is admitted.

Accessibility requirements: large labeled controls, keyboard operation, text status and color equivalents, no color-only or audio-only feedback, explicit TX/RX and format selection, four next-action choices. Independent assistive-technology testing pending.

## Historical test custody

The GLONASS-062 conversation reported a one-page 722-byte raster PDF and 27/27 matching embedded RGB, rendered RGB and reconstructed CMY samples, zero differences. Reported method: Python-authored PDF and independent renderer. Original PDF bytes, exact renderer identity/version, invocation and raw output were not recovered during this integration. Status REPORTED_PASS_UNVERIFIED, not a verified execution receipt. Do not substitute a new fixture for the original. The nine RGB triples in the new header reproduce the conversation's displayed artwork only.

## Qualification requirements

Reproduce under a new test ID with exact fixture bytes/hash, renderer/version, page dimensions, RGB/CMY streams, comparison output and negative cases. Preserve historical claims unchanged. Native MSVC build and independent accessibility qualification pending. No merge, hardware output or release authorized.
