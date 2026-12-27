/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "BIOFIZZ_FLOMOTION_XX_R02.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error FLOMOTION R15 requires native AMD64 MSVC
#endif
namespace F=GLONASS::FLOMOTION_R02;
namespace R=GLONASS::FLOMOTION_R01;
namespace X=GLONASS::BIOFIZZ::FLOMOTION_XX_R02;
namespace G=GLONASS::BIOFIZZ::ENGINE2D3D_R01;
static_assert(sizeof(void*)==8);
extern "C" F::U nutmeg_flomotion_product_r02(F::I x,F::I y,F::I nx,F::I ny,F::Product* out) noexcept {
 if(!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::product(x,y,nx,ny,*out));
}
extern "C" F::U nutmeg_flomotion_xy_r02(const R::ZCLINE::Frame* a,const R::ZCLINE::Frame* b,
 const R::PiPiPi::Layout* l,F::U x,F::U y,F::Folded* out) noexcept {
 if(!a||!b||!l||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::xy_fold(*a,*b,*l,x,y,*out));
}
extern "C" F::U nutmeg_flomotion_track_r02(const R::ZCLINE::Frame* const* frames,F::U n,
 F::U x,F::U y,F::B interpolation,F::Track* out) noexcept {
 if(!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::track(frames,n,x,y,static_cast<F::Interpolation>(interpolation),*out));
}
extern "C" F::U nutmeg_biofizz_xx_preview_r02(const R::ZCLINE::Frame* a,const R::ZCLINE::Frame* b,
 const R::PiPiPi::Layout* l,F::U x,F::U y,const G::Box* old_box,const G::Box* new_box,
 X::Preview* out) noexcept {
 if(!a||!b||!l||!old_box||!new_box||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(X::preview(*a,*b,*l,x,y,*old_box,*new_box,*out));
}
