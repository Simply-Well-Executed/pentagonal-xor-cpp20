# THAIZARKEEPERS native disk fixture
SPDX-License-Identifier: 0BSD

Baseline da22a9ba1d4a6c2ce69fcf02171b251ea944243a.
Native MSVC-only explicit operator-run executable. Supply one absolute
fresh directory path under trusted private local custody; the directory
must not exist. The fixture creates it and retains all evidence.
Checks exact 176-byte publication/retrieval, conflicting duplicate,
same-name mismatched timestamp, unchanged original bytes and a separately
created one-byte truncated receipt. Output must remain unchanged after
failed retrieval. No deletion, overwrite, retry or automatic CTest
execution. Build target only, explicit manual invocation with a new
directory for each run. Keep both runs and exit codes with exact HEAD.
Not a crash or power-loss test. No runtime evidence obtained.
4 GiB / 4096-byte page design unchanged. RELEASE HOLD.
