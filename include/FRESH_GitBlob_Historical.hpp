// SPDX-License-Identifier: 0BSD
#pragma once
#include "FRESH_GitBlob_SHA1.hpp"
namespace FRESH_GitBlob::Historical {
inline constexpr char archive_ref[]="9f9e1487c9821f5db13f00b24c8e6324f962846f";
inline constexpr char custody_ledger_blob[]="41abece6f5461ff458dc5cea8d4172eb89665b38";
inline constexpr char equivalence_ledger_blob[]="fc6bf5f7aa131758dcc54f7baaa81e826ca84094";
inline constexpr char checkout_audit_blob[]="40583f0120102624ce5585ae33715b32c82151e4";
struct Entry {
    const char* id;
    const wchar_t* archive;
    const char* expected;
    U64 bytes;
    U64 lf;
    const char* original_path;
    const char* original_commit;
};
inline constexpr Entry entries[]{
    {"P01", L"Archive\\Retired\\ci\\t-cross-posix.sh.txt", "e2d949f719f4d3d23106e53f2db554723a518aac", 14163ull, 324ull, "ci/t-cross-posix.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P02", L"Archive\\Retired\\ci\\Build-PlatformMatrix.sh.txt", "a02f5185182836422a60d94def0edb8dd9080359", 4955ull, 114ull, "ci/Build-PlatformMatrix.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P03", L"Archive\\Retired\\ci\\Run-GitHubCloud-Gamp4.sh.txt", "4d202ba79a80fd6e7759c11a7019c7b60fc37b25", 6126ull, 124ull, "ci/Run-GitHubCloud-Gamp4.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P04", L"Archive\\Retired\\ci\\Run-Native-Macos-Gamp4.sh.txt", "1910defc7140ad98f858e256156b78abbfa980c4", 5387ull, 117ull, "ci/Run-Native-Macos-Gamp4.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P05", L"Archive\\Retired\\ci\\Assemble-Gamp4-Release.sh.txt", "1f2cadfe17b79270207af7ec73e4e90e8c78f245", 5895ull, 105ull, "ci/Assemble-Gamp4-Release.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P06", L"Archive\\Retired\\ci\\Export-StdFreeInventory.sh.txt", "b86344a9027254967bbb4196a145f5a0d0488f2e", 3323ull, 69ull, "ci/Export-StdFreeInventory.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P07", L"Archive\\Retired\\ci\\MagicComb-LicensePolicy.sh.txt", "42fe70200a75801fb0682fa1c4fc3047333aab3f", 5148ull, 74ull, "ci/MagicComb-LicensePolicy.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P08", L"Archive\\Retired\\ci\\Build-Release-OciPayload.sh.txt", "2c1f31d88f61538ed250af3380c7312328e509f3", 2129ull, 40ull, "ci/Build-Release-OciPayload.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P09", L"Archive\\Retired\\ci\\Invoke-LocalDocker-Gamp4.sh.txt", "758417d2ff83b7a8c634e23c2ac09f3ef274036f", 6710ull, 126ull, "ci/Invoke-LocalDocker-Gamp4.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P10", L"Archive\\Retired\\ci\\docker\\Build-Android-NDK.sh.txt", "b8b51e4dfe32baf1eb93540d59d8a4d30a54141b", 3543ull, 74ull, "ci/docker/Build-Android-NDK.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P11", L"Archive\\Retired\\ci\\docker\\Run-Gamp4-Container.sh.txt", "7a1317b01eefb89a0cd18e51d43e21eba5a76f73", 4709ull, 102ull, "ci/docker/Run-Gamp4-Container.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P12", L"Archive\\Retired\\ci\\Run-CloudMagicComb-HeadTail.sh.txt", "4c55dccd10394bc5d967662fd3d53f7d6e31d05c", 12254ull, 225ull, "ci/Run-CloudMagicComb-HeadTail.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P13", L"Archive\\Retired\\ci\\Assert-AndroidLinux-NoPython.sh.txt", "f9c073b3bb49c7fe426b54cc08c58c0c02fc8255", 3051ull, 51ull, "ci/Assert-AndroidLinux-NoPython.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P14", L"Archive\\Retired\\ci\\Mirror-AndroidSourceStudy-GHCR.sh.txt", "e1c711b6e9f24486d0d93b739e83d62b9bc32491", 5137ull, 76ull, "ci/Mirror-AndroidSourceStudy-GHCR.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P15", L"Archive\\Retired\\ci\\Cloud-Repush-AndroidSourceStudy.sh.txt", "09e385fe5a6c36d3136ae5eb70311de7ddca789b", 5657ull, 90ull, "ci/Cloud-Repush-AndroidSourceStudy.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P16", L"Archive\\Retired\\ci\\Build-GitHubCloud-AndroidLinux-NoPython.sh.txt", "52c02dd1d2c3b259e64f31fbad5f276e02bd002e", 6943ull, 113ull, "ci/Build-GitHubCloud-AndroidLinux-NoPython.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"P17", L"Archive\\Retired\\ci\\Promote-VerifiedAndroidLinux-ToDockerHub.sh.txt", "970d68eb2cee567026747782e6e89248bf13a075", 8919ull, 155ull, "ci/Promote-VerifiedAndroidLinux-ToDockerHub.sh", "39ab0e4268133425e2dcc2c5df0af164ea8db79f"},
    {"v1", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-v1.sh.txt", "670ec9d5e1ce0f9e3f815df63ebbb883b37d4fca", 2886ull, 72ull, "ci/FRESH-GammaGamma.sh", "a63da626eb22c72b71352167f4f65dd73f43c14f"},
    {"v2", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-ping-v2.sh.txt", "f1870c1169ccdbb72f39a917dfa292a1b53c3f59", 5004ull, 138ull, "ci/FRESH-GammaGamma.sh", "c9ac166c73ce6711ccbb1f450859e638ac706e29"},
    {"v3", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-ping-v3.sh.txt", "0efd33eb495d951137e7181d44f659a447067110", 5172ull, 138ull, "ci/FRESH-GammaGamma.sh", "5106a2f04198186558148066fa611c07f6e00c64"},
    {"v4", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-ping-v4.sh.txt", "804472e09d501d3357a652f94d790c28135f30a3", 5172ull, 138ull, "ci/FRESH-GammaGamma.sh", "46202c914d9a528b4a21e94371de01664aadd38b"},
    {"v5", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-gamme-v5.sh.txt", "128eded7189fae4842e997b81686a33968f95035", 27508ull, 362ull, "ci/FRESH-GammaGamma.sh", "8e40d40d8929ee932bfac74a4b4c9d16e70f0439"},
    {"v6", L"Archive\\Retired\\ci\\FRESH-GammaGamma.art-eye-alternation-v6.sh.txt", "1fd7aa477c470e8ea3c79f71f8e23bd37cc653b4", 28628ull, 362ull, "ci/FRESH-GammaGamma.sh", "43a068f6efd92cb17f3833a4f9baca1cee56ecb2"},
    {"v7", L"Archive\\Retired\\ci\\FRESH-GammaGamma.coreao-heart-v7.sh.txt", "6e6cbbfaa17f72f8b14dd387b57e49c7efaffe4c", 41550ull, 488ull, "ci/FRESH-GammaGamma.sh", "e0ed0cfe6e3c0368023d0bcf9d1c678d422fd4a0"},
};
inline constexpr unsigned count=sizeof(entries)/sizeof(entries[0]);
constexpr bool hex40(const char* s) noexcept {
    if(!s) return false;
    for(unsigned i=0;i<40;++i) if(nibble(s[i])<0) return false;
    return s[40]==0;
}
template<class C> constexpr bool equal(const C* a,const C* b) noexcept {
    while(*a&&*a==*b) {++a;++b;} return *a==*b;
}
constexpr U64 total_bytes() noexcept {
    U64 total=0;for(const auto& e:entries) total+=e.bytes;return total;
}
constexpr U64 total_lf() noexcept {
    U64 total=0;for(const auto& e:entries) total+=e.lf;return total;
}
constexpr bool manifest_valid() noexcept {
    for(unsigned i=0;i<count;++i) {
        const auto& e=entries[i];
        if(!hex40(e.expected)||!hex40(e.original_commit)||!e.bytes||!e.lf||e.lf>e.bytes) return false;
        for(unsigned j=0;j<i;++j)
            if(equal(e.id,entries[j].id)||equal(e.archive,entries[j].archive)) return false;
    }
    return true;
}
static_assert(count==24);
static_assert(total_bytes()==219969ull);
static_assert(total_lf()==3677ull);
static_assert(manifest_valid());
}
