// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_PENTIBIT.hpp"
#include "GLONASS_MEMORYGON_FOUNDATION.hpp"
#include "GLONASS_MEMORYGON_UNIFIED.hpp"
namespace GLONASS::RADIANT::MEMORYGON {
namespace F=::GLONASS::MEMORYGON_FOUNDATION;
namespace O=F::O;
namespace P=PENTIBIT;
using U=F::U;
static_assert(O::PAGE==4096&&F::CAP==4294967296ULL&&O::CAP==34359738368ULL);
// Proposed accounting profile, not an allocator. External estimates must
// cover transitive stack, CNG/OS overhead and all other live backing.
struct Footprint {
 U pages{},frames{},composites{},metadata{},host{},ipc{},scratch{},restart{};
};
constexpr bool multiply(U count,U width,U& out) noexcept {
 if(!width||count>F::CAP/width)return false;
 out=count*width;return true;
}
constexpr bool charge(Footprint f,F::CHARGE& out) noexcept {
 U pages{},frames{},composites{};
 if(!multiply(f.pages,sizeof(P::Page),pages)||
 !multiply(f.frames,sizeof(P::F::FRAME),frames)||
 !multiply(f.composites,sizeof(P::M::Composite),composites))return false;
 // Staging combines separately owned frame and composite buffers.
 if(composites>F::CAP-frames)return false;
 F::CHARGE c{{pages,f.metadata,frames+composites,f.host,f.ipc,f.scratch,f.restart}};
 U total{};if(!F::sum(c,total)||!total)return false;
 out=c;return true;
}
// Caller retains exclusive authority and serializes ALL ledger calls.
// Reserve before creating backing, commit after successful allocation,
// cancel only after failed allocation cleanup, release after destruction.
// No independent RADIANT ledger or automatic token release.
template<unsigned N> constexpr bool reserve(F::LEDGER<N>& ledger,U owner,
 Footprint f,F::TOKEN& out) noexcept {
 F::CHARGE c{};return charge(f,c)&&ledger.reserve(owner,c,out);
}
constexpr bool logical_address(U address,O::TUCKEDINJEWEL& out) noexcept {
 return O::GLITZYTING(address,8,out);
}
constexpr bool logical_reconstruct(O::TUCKEDINJEWEL coordinate,U& out) noexcept {
 return O::ZIPPER(coordinate,8,out);
}
// Snapshot identity: committed + reserved + free == 4 GiB.
// Independent ledger audit remains required; this does not inspect OS usage.
constexpr bool conserved(F::SNAPSHOT s) noexcept {
 return s.committed<=F::CAP&&s.reserved<=F::CAP-s.committed&&
 s.free==F::CAP-s.committed-s.reserved;
}
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,
 ALLOCATES=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
