/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "BIOFIZZ_FLOMOTION_XX_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error FLOMOTION R14 requires native AMD64 MSVC
#endif
namespace F=GLONASS::FLOMOTION_R01;
namespace X=GLONASS::BIOFIZZ::FLOMOTION_XX_R01;
namespace G=GLONASS::BIOFIZZ::ENGINE2D3D_R01;
static_assert(sizeof(void*)==8);
extern "C" F::U nutmeg_flomotion_xy(const F::ZCLINE::Frame* a,const F::ZCLINE::Frame* b,
 const F::PiPiPi::Layout* l,F::Folded* out) noexcept {
 if(!a||!b||!l||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::xy_fold(*a,*b,*l,*out));
}
extern "C" F::U nutmeg_flomotion_map(const F::PiPiPi::Layout* l,const F::PiPiPi::Address* a,
 F::PiPiPi::XY* out) noexcept {
 if(!l||!a||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::PiPiPi::fold(*l,*a,*out));
}
extern "C" F::U nutmeg_flomotion_unmap(const F::PiPiPi::Layout* l,const F::PiPiPi::XY* p,
 F::PiPiPi::Address* out) noexcept {
 if(!l||!p||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(F::PiPiPi::unfold(*l,*p,*out));
}
extern "C" F::U nutmeg_biofizz_xx_preview(const F::ZCLINE::Frame* a,const F::ZCLINE::Frame* b,
 const F::PiPiPi::Layout* l,const G::Box* old_box,const G::Box* new_box,X::Preview* out) noexcept {
 if(!a||!b||!l||!old_box||!new_box||!out)return static_cast<F::U>(F::Status::REJECTED);
 return static_cast<F::U>(X::preview(*a,*b,*l,*old_box,*new_box,*out));
}
