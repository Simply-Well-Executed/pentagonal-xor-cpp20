// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_MULTIBUS.hpp"
#include "GLONASS_UNICORN_SHADERS.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::PAINTER {
namespace M=MULTIBUS;
namespace S=SHORTCODE;
namespace H=HAODA;
namespace D=SHADERS;
// CPU reference adapter, externally serialized. One immutable job per
// in-flight bus. No GPU execution or native thread launch is implied.
struct JOB {M::WORK work{};D::JOB draw{};};
struct RESULT {M::COMPLETION receipt{};H::PAGE page{};};
constexpr bool same(const M::WORK& a,const M::WORK& b) noexcept {
 const auto& x=a.route;const auto& y=b.route;
 return x.request.op==y.request.op&&x.request.bus==y.request.bus&&
 x.request.partition==y.request.partition&&x.request.sequence==y.request.sequence&&
 x.request.generation==y.request.generation&&x.engine==y.engine&&
 x.custody.partition==y.custody.partition&&x.custody.path==y.custody.path&&
 x.custody.generation==y.custody.generation&&a.payload==b.payload&&a.overhead==b.overhead;
}
inline bool reference(const D::JOB& job,H::PAGE& out) noexcept {
 const auto& b=job.balloon;TILE t{};RECEIPT r{};
 if(!raster(b.shape,job.x,job.z,b.ink,b.background,b.revision,t,r))return false;
 D::pack(t,out);return true;
}
template<unsigned W> class PIPELINE {
 M::SCHEDULER<W,1> scheduler_{};
 JOB jobs_[W]{};
 bool occupied_[W]{},flying_[W]{};
public:
 PIPELINE() noexcept=default;
 PIPELINE(const PIPELINE&)=delete;
 PIPELINE& operator=(const PIPELINE&)=delete;
 bool initialize(U host,U staging,U limit,U lane_limit,U reserve) noexcept {
  // Include adapter storage beyond the scheduler itself.
  constexpr U extra=sizeof(PIPELINE)-sizeof(M::SCHEDULER<W,1>);
  if(host> M::O::BANK||extra>M::O::BANK-host)return false;
  return scheduler_.initialize(host+extra,staging,limit,lane_limit,reserve);
 }
 bool advance(U beat) noexcept{return scheduler_.advance(beat);}
 U outstanding() const noexcept{return scheduler_.outstanding();}
 bool submit(const JOB& job,const S::CAPABILITY& cap,const CUSTODY& c) noexcept {
  const auto& w=job.work;unsigned b=w.route.request.bus;
  if(b>=W||occupied_[b]||w.route.request.op!=S::OP::PAINTER||
     w.route.engine!=S::ENGINE::CPU||w.payload!=sizeof(H::PAGE)||
     !job.draw.balloon.revision)return false;
  H::PAGE expected{};if(!reference(job.draw,expected))return false;
  if(!scheduler_.submit(w,cap,c))return false;
  jobs_[b]=job;occupied_[b]=true;return true;
 }
 bool dispatch(unsigned b,const CUSTODY& c,JOB& out) noexcept {
  if(b>=W||!occupied_[b]||flying_[b])return false;
  M::WORK w{};if(!scheduler_.dispatch(b,c,w))return false;
  // Both stores were admitted together and are private.
  if(!same(w,jobs_[b].work))return false;
  flying_[b]=true;out=jobs_[b];return true;
 }
 // Compare all 4096 bytes against an independently recomputed reference.
 // Only then release scheduler reservation and publish caller output.
 bool complete(const RESULT& result,const CUSTODY& c,H::PAGE& out) noexcept {
  unsigned b=result.receipt.bus;
  if(b>=W||!occupied_[b]||!flying_[b]||
     !M::matches(jobs_[b].work,result.receipt)||!c.permits(result.receipt.custody))return false;
  H::PAGE expected{};
  if(!reference(jobs_[b].draw,expected)||!H::equal(expected,result.page))return false;
  auto receipt=result.receipt;receipt.verified=true;
  if(!scheduler_.complete(receipt,c))return false;
  out=result.page;clear(b);return true;
 }
 bool reconcile(const M::COMPLETION& r,const CUSTODY& c,bool stopped) noexcept {
  unsigned b=r.bus;
  if(b>=W||!occupied_[b]||!scheduler_.discard_stale(r,c,stopped))return false;
  clear(b);return true;
 }
private:
 void clear(unsigned b) noexcept {jobs_[b]={};occupied_[b]=false;flying_[b]=false;}
};
inline bool execute_cpu(const JOB& job,RESULT& out) noexcept {
 if(job.work.route.engine!=S::ENGINE::CPU||job.work.route.request.op!=S::OP::PAINTER)return false;
 TILE tile{};D::WITNESS witness{};
 const auto& d=job.draw;
 if(!D::render(d.balloon,d.x,d.z,tile,witness))return false;
 RESULT r{};D::pack(tile,r.page);
 r.receipt={job.work.route.custody,job.work.route.request.bus,job.work.route.request.sequence,false};
 out=r;return true;
}
inline bool regression() noexcept {
 PIPELINE<8> p;CUSTODY c;S::CAPABILITY cap{true,false};
 if(!p.initialize(0,16384,32768,8192,4096)||!p.advance(1))return false;
 S::ROUTE route{};
 if(!S::calculate({S::OP::PAINTER,7,1,1,1},8,cap,c,PATH::SOUTH,route))return false;
 D::BALLOON balloon{{0,0,21,21,2,1,2},{7,8,9,255},{},1};
 JOB j{{route,4096,20},{balloon,-32,-32}},work{};
 if(!p.submit(j,cap,c)||p.submit(j,cap,c)||!p.dispatch(7,c,work)||p.dispatch(7,c,work))return false;
 RESULT r{};H::PAGE out{};out.word[0]=123;
 if(!execute_cpu(work,r))return false;
 auto bad=r;bad.page.word[511]^=1;
 if(p.complete(bad,c,out)||out.word[0]!=123||p.outstanding()!=4116||
 !p.complete(r,c,out)||!H::equal(out,r.page)||p.complete(r,c,out)||p.outstanding())return false;
 if(!S::calculate({S::OP::PAINTER,7,1,2,1},8,cap,c,PATH::SOUTH,j.work.route)||
 !p.submit(j,cap,c)||!p.dispatch(7,c,work)||!execute_cpu(work,r))return false;
 if(!c.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||p.complete(r,c,out))return false;
 r.receipt.verified=true;
 return !p.reconcile(r.receipt,c,false)&&p.reconcile(r.receipt,c,true)&&p.outstanding()==0;
}
inline constexpr bool NATIVE_QUALIFIED=false,GPU_QUALIFIED=false,RELEASE_HOLD=true;
}
