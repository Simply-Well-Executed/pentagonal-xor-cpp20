// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_ENDLESS_COREAO.hpp"
namespace GLONASS::UNICORN::QUARTERBACK {
namespace E=ENDLESS_COREAO;namespace H=E::H;namespace S=SHADERS;
struct WORK {E::TICKET ticket{};S::JOB job{};};
struct COMPLETION {WORK work{};H::PAGE page{};S::WITNESS witness{};};
constexpr bool same_job(const S::JOB& a,const S::JOB& b) noexcept {
 const auto& x=a.balloon;const auto& y=b.balloon;
 const auto& p=x.shape;const auto& q=y.shape;
 return a.x==b.x&&a.z==b.z&&x.revision==y.revision&&
 p.cx==q.cx&&p.cz==q.cz&&p.a==q.a&&p.b==q.b&&p.mod==q.mod&&p.record==q.record&&p.source==q.source&&
 S::pixel_equal(x.ink,y.ink)&&S::pixel_equal(x.background,y.background);
}
template<unsigned N> bool throw_work(E::RING<N>& ring,U seq,U route,const S::JOB& job,WORK& out) noexcept {
 SCALAR s{};if(!job.balloon.revision||job.x< -1024||job.x>961||job.z< -1024||job.z>961||
 !prepare(job.balloon.shape,s))return false;
 E::TICKET t{};if(!ring.dispatch(seq,job.balloon.shape.source,{route,job.balloon.revision},t))return false;
 out={t,job};return true;
}
inline bool execute(const WORK& w,COMPLETION& out) noexcept {
 TILE t{};COMPLETION c{};c.work=w;
 if(!S::render(w.job.balloon,w.job.x,w.job.z,t,c.witness))return false;
 S::pack(t,c.page);out=c;return true;
}
template<unsigned N> bool catch_work(E::RING<N>& ring,const WORK& expected,const COMPLETION& c) noexcept {
 if(!E::same(expected.ticket,c.work.ticket)||!same_job(expected.job,c.work.job))return false;
 const auto& b=expected.job.balloon;const auto& w=c.witness;TILE t{};RECEIPT r{};H::PAGE p{};
 if(!raster(b.shape,expected.job.x,expected.job.z,b.ink,b.background,b.revision,t,r))return false;
 if(w.raster.record!=r.record||w.raster.source!=r.source||w.raster.revision!=r.revision||
 w.raster.x!=r.x||w.raster.z!=r.z||w.raster.covered!=r.covered||w.raster.samples!=r.samples||
 w.evaluated>r.samples||w.reused!=r.samples-w.evaluated)return false;
 S::pack(t,p);return ring.catch_page(expected.ticket,c.page,p);
}
inline constexpr bool RELEASE_HOLD=true;
}
