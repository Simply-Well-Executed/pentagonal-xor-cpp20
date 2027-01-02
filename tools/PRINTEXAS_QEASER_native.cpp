// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_QEASER_DRIVER.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_SIGMA.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
namespace C=SUNGMICALIFORNIA;
namespace J=C::J;
namespace A=PRINTEXAS::QEASER_DRIVER;
namespace D=DIRVE_PRIME;
// Private, caller-selected new staging path only. No physical printer,
// raw disk, spooler, network, kernel driver or automatic publication.
int wmain(int argc,wchar_t** argv) {
    if(argc!=2 || !argv[1] || !*argv[1]) return 1;
    // Require ordinary drive-qualified absolute path; reject device namespaces,
    // alternate streams, UNC and relative paths. Caller owns directory custody.
    const wchar_t* path=argv[1];
    if(!((path[0]>=L'A'&&path[0]<=L'Z')||(path[0]>=L'a'&&path[0]<=L'z'))
       || path[1]!=L':' || path[2]!=L'\\' || !path[3]) return 2;
    for(unsigned i=3;path[i];++i) if(path[i]==L':'||path[i]==L'/'||
        path[i]==L'*'||path[i]==L'?') return 2;
    J::RECORD a{}; a.string.bytes[0]=49; a.string.length=1;
    a.charset.scalar=0x31; a.integer.value=7; a.custody={23,1,1};
    auto b=a; b.string.bytes[0]=50; b.charset.scalar=0x32; b.custody.revision=2;
    auto c=b; c.custody.revision=3;
    // Synthetic fixture flags only, never real independent attestations.
    J::EVIDENCE e{{J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,J::WITNESS::VERIFIED,
        J::WITNESS::VERIFIED,J::WITNESS::VERIFIED}};
    C::MPEGc m{};
    if(C::COREAO(a,c,b,m)!=J::STATUS::PASS) return 3;
    char scratch[4096]{},pdf[8192]{},back[8192]{};
    const auto r=qeaser::QEASER(m,b,&a,&c,e,{0},scratch,4096,pdf,8192);
    const D::ENDPOINT endpoint{1,1,D::DEVICE::PARALLEL_CONTROLLER,D::BUS::VIRTUAL};
    A::PRINT_COORDINATOR Q(endpoint); A::JOB job{};
    if(Q.enqueue(r,pdf,8192,1,1,0)!=D::STATE::ACCEPTED ||
       Q.transfer(job)!=D::STATE::ACCEPTED ||
       Q.account().queue.pending!=0 || !Q.account().conserved() || !A::network_witness(job,pdf,8192) ||
       Q.dispatch(0,1)!=D::STATE::ACCEPTED) return 4;
    HANDLE h=CreateFileW(path,GENERIC_WRITE|GENERIC_READ,0,nullptr,CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
    if(h==INVALID_HANDLE_VALUE) return 5;
    // Refuse non-disk handles; no overwrite and no deletion on failure.
    if(GetFileType(h)!=FILE_TYPE_DISK) { CloseHandle(h); return 6; }
    DWORD written=0,read=0;
    LARGE_INTEGER zero{},size{};
    bool ok=WriteFile(h,pdf,r.bytes,&written,nullptr)&&written==r.bytes
        && FlushFileBuffers(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==r.bytes
        && SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)
        && ReadFile(h,back,r.bytes,&read,nullptr)&&read==r.bytes;
    if(!CloseHandle(h)) ok=false;
    if(!ok) return 7;
    const auto witness=PRINTEXAS::BIPIDI_PIPI::inspect(pdf,r.bytes,back,read);
    if(witness.status!=PRINTEXAS::BIPIDI_PIPI::STATUS::PASS ||
       witness.completed!=3 || witness.bytes!=r.bytes) return 8;
    const auto sigma=PRINTEXAS::SIGMA::SigmaPiSigmaROLLSigmaDi(pdf,r.bytes,back,read);
    if(sigma.status!=PRINTEXAS::SIGMA::STATUS::NEEDS_REVIEW || sigma.completed!=3) return 10;
    // Structural staging completion is not release approval.
    D::COMPLETION observed{endpoint,1,1,r.bytes,0,true},retired{};
    if(Q.observe(observed)!=D::STATE::ACCEPTED ||
       Q.retire(0,1,retired)!=D::STATE::COMPLETE ||
       !retired.success || retired.bytes!=r.bytes ||
       Q.recycle(0,1)!=D::STATE::ACCEPTED) return 9;
    const auto accounting=Q.account();
    if(!accounting.conserved() || accounting.queue.admitted!=1 ||
       accounting.succeeded!=1 || accounting.in_flight || accounting.failed ||
       accounting.queue.cancelled) return 11;
    return 0;
}
