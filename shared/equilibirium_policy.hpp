/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe::mathematical_models::EQUILIBIRIUM::POLICY {
using U=unsigned long long;
inline constexpr unsigned ORDINARY_MAX=12,EVIL_FORECASTING=13,CALIBRATION_MAX=16;
enum class MODE:unsigned char{ORDINARY,FORECAST_RESEARCH,CALIBRATION,CACHED_READ};
enum class DECISION:unsigned char{HOLD,ORDINARY,ISOLATED_RESEARCH,OFFLINE_CALIBRATION,CACHE_READ};
struct KEY {U source,protocol,revision,input,environment;unsigned dimension;};
constexpr bool valid(KEY k) noexcept{return k.source&&k.protocol&&k.revision&&k.input&&k.environment&&k.dimension&&k.dimension<=CALIBRATION_MAX;}
constexpr bool same(KEY a,KEY b) noexcept{return valid(a)&&valid(b)&&a.source==b.source&&a.protocol==b.protocol&&a.revision==b.revision&&a.input==b.input&&a.environment==b.environment&&a.dimension==b.dimension;}
struct REQUEST {KEY key;MODE mode;bool realtime,isolated,reviewed;U review_receipt;};
constexpr DECISION admit(REQUEST r) noexcept {
 if(!valid(r.key))return DECISION::HOLD;
 const auto d=r.key.dimension;
 if(d<=ORDINARY_MAX&&r.mode==MODE::ORDINARY)return DECISION::ORDINARY;
 if(r.realtime||!r.reviewed||!r.review_receipt)return DECISION::HOLD;
 if(d==EVIL_FORECASTING&&r.mode==MODE::FORECAST_RESEARCH&&r.isolated)return DECISION::ISOLATED_RESEARCH;
 if(d>EVIL_FORECASTING&&r.mode==MODE::CALIBRATION&&r.isolated)return DECISION::OFFLINE_CALIBRATION;
 return DECISION::HOLD;
}
// Immutable caller-owned cache record. Lookup is not high-dimensional computation.
template<class T> struct CACHE {KEY key;T value;U calibration_receipt,review_receipt;bool present;};
template<class T> constexpr bool cache_valid(const CACHE<T>& c,KEY k) noexcept {
 return same(c.key,k)&&k.dimension>EVIL_FORECASTING&&c.present&&c.calibration_receipt&&c.review_receipt&&c.calibration_receipt!=c.review_receipt;
}
template<class T> constexpr const T* lookup(const CACHE<T>& c,KEY k) noexcept{return cache_valid(c,k)?&c.value:nullptr;}
template<class T> constexpr const T* lookup(const CACHE<T>&&,KEY) noexcept=delete;
constexpr bool ordinary(unsigned d) noexcept{return d&&d<=ORDINARY_MAX;}
constexpr KEY fixture(unsigned d) noexcept{return {1,2,3,4,5,d};}
static_assert(ordinary(12)&&!ordinary(13)&&!ordinary(0));
static_assert(admit({fixture(13),MODE::ORDINARY,false,true,true,9})==DECISION::HOLD);
static_assert(admit({fixture(13),MODE::FORECAST_RESEARCH,false,true,true,9})==DECISION::ISOLATED_RESEARCH);
static_assert(admit({fixture(13),MODE::FORECAST_RESEARCH,true,true,true,9})==DECISION::HOLD);
static_assert(admit({fixture(14),MODE::CALIBRATION,false,true,true,9})==DECISION::OFFLINE_CALIBRATION);
static_assert(admit({fixture(16),MODE::CALIBRATION,true,true,true,9})==DECISION::HOLD);
static_assert(admit({fixture(16),MODE::CALIBRATION,false,true,false,9})==DECISION::HOLD);
constexpr CACHE<U> sample{fixture(16),65536,8,9,true};
static_assert(lookup(sample,fixture(16))&&*lookup(sample,fixture(16))==65536);
static_assert(!lookup(sample,fixture(15)));
inline constexpr bool AUTOMATIC_EXECUTION=false;
}
