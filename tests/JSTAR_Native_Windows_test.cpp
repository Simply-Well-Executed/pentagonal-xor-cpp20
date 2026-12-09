// SPDX-License-Identifier: 0BSD
#include "../include/JSTAR_Native_Windows.hpp"
namespace J=JSTAR::Native;
namespace W=FRESH_GitBlob::Windows;
static_assert(J::ticks(FILETIME{0xffffffffu,0xffffffffu})==~J::U64(0));
struct Observer {
    unsigned calls{};
    bool operator()(HANDLE h) noexcept {
        ++calls;
        return h!=INVALID_HANDLE_VALUE && GetFileType(h)==FILE_TYPE_DISK;
    }
};
int main() {
    Observer o;
    J::SHA256::Digest expected{};
    if(J::capture(0,1,expected,o).state!=J::State::invalid_request||o.calls) return 1;
    const DWORD pid=GetCurrentProcessId();
    J::U64 birth=0;
    if(!J::birth_of(GetCurrentProcess(),birth)) return 2;
    if(J::capture(pid,birth^1ull,expected,o).state!=J::State::birth_mismatch||o.calls) return 3;
    wchar_t path[J::capacity]{};
    if(!J::image(GetCurrentProcess(),path)) return 4;
    // Test-only baseline: self-observed digest is NOT an approved production pin.
    J::SHA256::Evidence baseline{};
    auto collect=[&](HANDLE h,const W::detail::Stamp&) noexcept {
        W::Result r{};
        baseline=J::SHA256::repeat(h);
        r.status=baseline.complete?W::Status::verified:W::Status::hash_failed;
        return r;
    };
    const auto custody=W::observe_file(path,collect);
    if(!custody.observation_complete||custody.status!=W::Status::verified||!baseline.complete) return 5;
    expected=baseline.digest;
    auto wrong=expected;wrong.bytes[0]^=1;
    const auto bad=J::capture(pid,birth,wrong,o);
    if(bad.state!=J::State::digest_mismatch||bad.expected_digest_matched||o.calls) return 6;
    auto r=J::capture(pid,birth,expected,o);
    if(r.state!=J::State::observed_path_candidate||o.calls!=1||
       r.pid!=pid||r.birth!=birth||!r.path[0]||!r.expected_digest_matched||
       !r.sha256.complete||!J::SHA256::equal(r.sha256.digest,expected)) return 7;
    return 0;
}
