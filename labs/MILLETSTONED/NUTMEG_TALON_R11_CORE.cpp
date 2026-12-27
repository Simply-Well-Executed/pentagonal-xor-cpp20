// SPDX-License-Identifier: 0BSD
#include "NUTMEG_BIOFIZZ_CHROMATIDS.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error BIOFIZZ CHROMATIDS requires native AMD64 MSVC
#endif
namespace B=pxor::nutmeg::biofizz_chromatids;
// One local serialized scan, not a persistent lock or external scheduler.
extern "C" pxor::u64 nutmeg_chromatids_scan(pxor::u64 authority,
    const pxor::u8* gate,pxor::usize gn,const pxor::u8* frame,pxor::usize n) noexcept {
    if(!frame||n!=B::CHROMATIDS)return static_cast<pxor::u64>(B::Status::REJECTED);
    B::CENTROMERE c;B::Grant g{};
    auto s=c.bind(authority,gate,gn);
    if(s!=B::Status::PASS)return static_cast<pxor::u64>(s);
    for(pxor::u64 i=0;i<5;++i){
        s=c.acquire(i,g);
        if(s!=B::Status::PASS)return static_cast<pxor::u64>(s);
        s=c.check(g,frame+i*32,32);
        if(s!=B::Status::PASS)return static_cast<pxor::u64>(s);
        s=c.release(g);
        if(s!=B::Status::PASS)return static_cast<pxor::u64>(s);
    }
    return static_cast<pxor::u64>(c.complete(frame,n));
}
