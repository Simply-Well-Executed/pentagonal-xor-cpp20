# GLONASS pass 1: 04 through 07, commence 03 revision 02
SPDX-License-Identifier: 0BSD
Baseline 425e38d3cf108060fb8936b2387034d503ff7367.
04 revision 03: 6824deeee1ada7a3f53771984f1821255ef4d030.
03 revision 02: dbb6880fe6cb3b3954bb8111735931955d4d5ec6.
E57: Epoch alone does not distinguish fabric instances; bind receipt to fabric and source.
E58: Disable copying live queue wrappers; caller still must allocate unique instance/epoch identities.
E59: Frame identity must match JEWEL source, datum and revision. Payload bytes/value are not transported or authenticated by this wrapper.
E60: Preserve measurement scale with statistics; physical variance denominator includes scale squared.
E61: Reject unsigned IDs outside signed 07 row domain before writing any output.
E62: 07 exported rows are a view; revisions and scale remain in LONGA. Gates 05/06 remain design obligations, not observed failures.
Native MSVC NOT_TESTED. No clinical data or driver integration. RELEASE HOLD.
