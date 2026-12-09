# G413 JSTAR — SHA-256 known-answer and CNG dependency qualification

SPDX-License-Identifier: 0BSD

Status: SOURCE_REVIEW_AND_KAT_DESIGN; NATIVE_EXECUTION_PENDING; DEPENDENCY_ADMISSION_PENDING; RELEASE=HOLD.

Baseline bd416c3324c34aa0e4aecf47e847714f4ac302f5. Provider-length check 2ca2cabffcebdfa417e70f787639ef9091774421; fixed answers d469b9f21951144d08318584bb69401a1138c5fd; CMake registration eba3938c568320aeb983cb46cf0d541d14dce7bf.

## Independent known answers

Four byte messages: empty, ASCII abc, ASCII abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq (56 bytes), and one million ASCII a bytes. Expected digests are fixed in tests/JSTAR_SHA256_KAT.cpp, not generated using the provider under test. RFC 6234 section 8.5 and NIST SHA examples are reference evidence; empty-message answer is the standard SHA-256 empty digest. Positive and one-bit altered expected digest cases for each, plus invalid handle rejection. Nine designed cases, no runtime receipt. Repeated provider calls are repeatability checks, not independent cryptographic implementations. CMake generates disposable build-tree inputs, not historical evidence. No newline conversion or shell needed.

## CNG source dependency inventory

SDK header bcrypt.h, import library bcrypt.lib, runtime bcrypt.dll, explicit MS_PRIMITIVE_PROVIDER and BCRYPT_SHA256_ALGORITHM. Provider implementation and transitive modules are OS-version dependent; do not infer exact DLL identity from API name. Direct CNG calls: BCryptOpenAlgorithmProvider, BCryptGetProperty, BCryptCreateHash, BCryptHashData, BCryptFinishHash, BCryptDestroyHash, BCryptCloseAlgorithmProvider. Query BCRYPT_HASH_LENGTH and require exactly 32 bytes and correct returned property length before hashing. Provider-managed object allocation is documented for Windows 7 onward; FRESH native filesystem API requirements may impose a higher minimum. No claim of heap-free operation. All nonzero CNG statuses fail closed. Cleanup failure invalidates evidence.

CMake explicitly links kernel32 and bcrypt for JSTAR tests. Normal MSVC startup, FRESH dynamic NtCreateFile resolution and OS imports remain unqualified under zero-call/zero-dynamic-import/CRT-free constraints. 0BSD applies to authored source, not Windows SDK or runtime binaries; dependency approval must be separately established. No SDK redistribution or new license approval is implied. No network API or POSIX/STD API introduced by this source; full binary and transitive behavior remain unobserved.

## Native admission evidence required

Record exact source/tree, compiler, SDK, CMake 3.30.0, target architecture, OS build, executable hash, PE static and delay imports, actual loaded provider module paths/versions/hashes/signatures and component approval. Inspect CRT and prohibited imports, qualify dynamic resolution and provider allocation explicitly, check no external provider fallback. Require successful native CTest jstar_sha256_known_answers with exact fixture byte lengths, all nine cases and exit zero; retain stdout/stderr and provenance. Add independent per-case receipts, provider error injection and cleanup failure tests in later qualification. FIPS algorithm selection is not FIPS module validation: exact OS module/version, applicable CMVP certificate and approved configuration must be established separately if required. Existing JSTAR admission policy untouched.

References: https://www.rfc-editor.org/rfc/rfc6234 ; https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines/example-values ; https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatehash ; https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgetproperty ; https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptopenalgorithmprovider ; https://learn.microsoft.com/en-us/windows/security/security-foundations/certification/fips-140-validation .

No native compilation, runtime testing, PE inspection or dependency admission observed. No historic file writes, no manual workflow trigger. RELEASE=HOLD.
