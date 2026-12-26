/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "BIOFIZZ_ENGINE2D3D_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error ENGINE2D3D R01 requires native AMD64 MSVC
#endif
namespace G=GLONASS::BIOFIZZ::ENGINE2D3D_R01;
static_assert(sizeof(G::Z)==8);
// Typed native same-toolchain boundary only. Caller supplies valid readable
// objects, writable output, stable snapshots and serialized access.
extern "C" G::U nutmeg_engine_delta(const G::Factors* f,G::Z n,G::Delta* out) noexcept {
    if(!f||!out)return static_cast<G::U>(G::Status::REJECTED);
    return static_cast<G::U>(G::fast(*f,n,*out));
}
extern "C" G::U nutmeg_engine_audit(const G::Factors* f,G::Z n,const G::Order* o,G::Witness* out) noexcept {
    if(!f||!o||!out)return static_cast<G::U>(G::Status::REJECTED);
    return static_cast<G::U>(G::audit(*f,n,*o,*out));
}
extern "C" G::U nutmeg_engine_geometry(const G::Box* a,const G::Box* b,G::Geometry* out) noexcept {
    if(!a||!b||!out)return static_cast<G::U>(G::Status::REJECTED);
    return static_cast<G::U>(G::geometry(*a,*b,*out));
}
extern "C" G::U nutmeg_engine_parcel(const G::Box* a,const G::Box* b,G::I px,G::I py,
    const G::Box* neighbors,G::Z n,G::Geometry* out) noexcept {
    if(!a||!b||!out)return static_cast<G::U>(G::Status::REJECTED);
    return static_cast<G::U>(G::parcel_edit(*a,*b,px,py,neighbors,n,*out));
}
