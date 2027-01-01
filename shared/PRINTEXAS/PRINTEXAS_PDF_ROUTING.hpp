/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::PDF_ROUTING {
enum class DIRECTION : unsigned char { TX, RX };
enum class FORMAT : unsigned char { RASTER, PDF };
enum class STAGE : unsigned char {
 INTERPRET, RASTERIZE, SEPARATE_CMY, BYLIGHT_ENCODE,
 PRINT_OUTPUT, ACQUIRE, BYLIGHT_DECODE, RECONSTRUCT,
 PACKAGE_PDF, ALONZ
};
inline constexpr STAGE TX_PDF[]{STAGE::INTERPRET,STAGE::RASTERIZE,STAGE::SEPARATE_CMY,STAGE::BYLIGHT_ENCODE,STAGE::PRINT_OUTPUT,STAGE::ALONZ};
inline constexpr STAGE TX_RASTER[]{STAGE::SEPARATE_CMY,STAGE::BYLIGHT_ENCODE,STAGE::PRINT_OUTPUT,STAGE::ALONZ};
inline constexpr STAGE RX_PDF[]{STAGE::ACQUIRE,STAGE::BYLIGHT_DECODE,STAGE::RECONSTRUCT,STAGE::PACKAGE_PDF,STAGE::ALONZ};
inline constexpr STAGE RX_RASTER[]{STAGE::ACQUIRE,STAGE::BYLIGHT_DECODE,STAGE::RECONSTRUCT,STAGE::ALONZ};
struct ROUTE { const STAGE* stages{}; unsigned count{}; };
constexpr ROUTE SELECT(DIRECTION d, FORMAT f) noexcept {
 if(d==DIRECTION::TX) {
  if(f==FORMAT::PDF)return {TX_PDF,6};
  if(f==FORMAT::RASTER)return {TX_RASTER,4};
 }
 if(d==DIRECTION::RX) {
  if(f==FORMAT::PDF)return {RX_PDF,5};
  if(f==FORMAT::RASTER)return {RX_RASTER,4};
 }
 return {};
}
struct RGB { unsigned char r{},g{},b{}; };
struct CMY { unsigned char c{},m{},y{}; };
static_assert(static_cast<unsigned char>(255)==255 && static_cast<unsigned char>(256)==0);
constexpr CMY TX(RGB p) noexcept {return {static_cast<unsigned char>(255-p.r),static_cast<unsigned char>(255-p.g),static_cast<unsigned char>(255-p.b)};}
constexpr RGB RX(CMY p) noexcept {return {static_cast<unsigned char>(255-p.c),static_cast<unsigned char>(255-p.m),static_cast<unsigned char>(255-p.y)};}
constexpr bool SAME(RGB a,RGB b) noexcept{return a.r==b.r&&a.g==b.g&&a.b==b.b;}
inline constexpr RGB SPRUCE[]{ {255,0,255},{255,255,0},{255,0,255},{0,0,255},{1,1,128},{0,255,0},{255,255,255},{0,255,255},{255,255,255} };
constexpr bool FIXTURE_ROUND_TRIP() noexcept {
 for(const auto& p:SPRUCE)if(!SAME(p,RX(TX(p))))return false;
 return true;
}
static_assert(FIXTURE_ROUND_TRIP());
static_assert(TX_PDF[4]==STAGE::PRINT_OUTPUT && TX_RASTER[2]==STAGE::PRINT_OUTPUT);
static_assert(RX_PDF[3]==STAGE::PACKAGE_PDF && RX_RASTER[2]==STAGE::RECONSTRUCT);
static_assert(SELECT(static_cast<DIRECTION>(255),FORMAT::PDF).count==0);
static_assert(SELECT(DIRECTION::TX,static_cast<FORMAT>(255)).count==0);
inline constexpr bool PDF_REQUIRED=false, PDF_CODEC_IMPLEMENTED=false, HARDWARE_OUTPUT_IMPLEMENTED=false, NATIVE_QUALIFIED=false;
}
