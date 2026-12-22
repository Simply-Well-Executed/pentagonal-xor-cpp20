# PRINTEXAS FART RX
SPDX-License-Identifier: 0BSD

RELEASE HOLD. Existing PR 454, branch milletstoned/application-r01.
Starting HEAD 3e87484b13340c5e20e96cde4de8d9890a02f9c2.
Existing TX and RX_DREAM preserved. User-mode WIA client, not an installable driver.

| Lot | Scope | State |
|---|---|---|
| FART.01 | Bounded native WIA enumeration | Source candidate |
| FART.02 | Exact unique device ID selection | Source candidate, fixture authored |
| FART.03 | Read-only device capabilities/status | Pending |
| FART.04 | Explicit authorized scan transfer, cancellation | Pending |
| FART.05 | Immutable original bytes, SHA-256 and durable custody | Pending |
| FART.06 | Validate actual pixel format and stride | Pending |
| FART.07 | Derived four-channel reversible packing; no Q | Exploratory |
| FART.08 | RX_DREAM integration and PDF publication | Pending |
| FART.09 | Native MSVC/CTest and hardware qualification | Pending |

User-reported Brother HL-L2395DW baseline: HTTP eSCL ScannerCapabilities and ScannerStatus returned 200, state Idle under static IPv4. WIA listed Microsoft eSCL, WSD and Brother LAN registrations in Windows PowerShell 5.1. Unicast short-name DNS and local HTTPS trust failures observed; neither attributed to PaperPort. No private addresses, serials or raw captures included. Scanner acquisition not yet demonstrated.

FART palette: TORQUE FFFF00, MIRAGE 800020, CYAN 00FFFF, MARINE F3F4F5. Ordered conceptual fusion; no calibrated spectral or NTSC claim. Preserve original bytes separately. No Q added to this transform; unrelated existing Q contracts unchanged.

Native Windows, CMake 3.30.0, MSVC C++20:
    cmake -S ci/fart_rx -B build/fart_rx
    cmake --build build/fart_rx --config Release
    ctest --test-dir build/fart_rx -C Release --output-on-failure

No build or test receipt claimed. WIA COM enumeration may use the installed provider's network transport; no direct network imports added. Explicit host invocation only; no scan, printing, automatic default selection, network reconfiguration or certificate bypass. Windows SDK compatibility, COM behavior, linking, actual device selection, physical acquisition and repository-wide gate integration remain HOLD. No merge.

## Batch 02–03 successor checkpoint

Batch 02 HEAD cf6f1a91c2e1c37d5c33c03e9e58eff405b3b45d reconciled on existing PR 454.
FART.03: native read-only WIA item property inspection candidate, reports current resolution and extent, not supported ranges. Operational state remains UNKNOWN.
FART.04: explicit request/attempt/receipt contracts and callback prototype; acquire_bmp deliberately returns HOLD/E_NOTIMPL. Bounded exclusive-create stream, durable intent, native download and cancellation qualification remain outstanding. No scan performed.
FART.05: bounded-memory native BCrypt SHA-256 file readback candidate and matching custody contracts. Actual durable original storage, independent file identity/readback, known-answer runtime fixtures and power-loss testing remain outstanding.
FART.06–09 unchanged. Prior rows above retained as historical batch 01 state; this section is the successor status.
Native MSVC/CTest NOT_TESTED; no physical scanner access or merge. No direct networking or new workflow.
