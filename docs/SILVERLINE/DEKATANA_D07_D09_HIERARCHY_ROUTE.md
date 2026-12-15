# D07 / D08 / D09 hierarchy custody route
SPDX-License-Identifier: 0BSD

Baseline bab22467f6476da3ba422f9214c8b1ab1061bf4e.
Explicit PR/LOT-to-magazine binding includes full catalog/object/revision.
Resolve canonical ROSÉ area and partition before verifying independently
retained magazine manifest commitment and deriving BLOCKCHANGE extents.
Do not infer source identity from route, area, byte extent or LOT number.
Account subtotal excludes native storage overhead and external metadata.
READY means manifest consistency, not verification of all payload bytes,
native persistence, source authentication or release authority.
New regression corpus extends the existing hierarchy fixture by copy,
leaving its prior test source intact. Synthetic mappings and seals only.
Native MSVC and CTest results unavailable. RELEASE HOLD.
