// SPDX-License-Identifier: 0BSD
#include "../include/JSTAR_Native_Windows.hpp"
namespace J=JSTAR::Native;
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
    if(J::capture(0,1,o).state!=J::State::invalid_request||o.calls) return 1;
    const DWORD pid=GetCurrentProcessId();
    J::U64 birth=0;
    if(!J::birth_of(GetCurrentProcess(),birth)) return 2;
    if(J::capture(pid,birth^1ull,o).state!=J::State::birth_mismatch||o.calls) return 3;
    auto r=J::capture(pid,birth,o);
    if(r.state!=J::State::observed_path_candidate||o.calls!=1||
       r.pid!=pid||r.birth!=birth||!r.path[0]) return 4;
    return 0;
}
