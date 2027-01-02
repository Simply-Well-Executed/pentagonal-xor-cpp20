// SPDX-License-Identifier: 0BSD
#pragma once
#include "../ALLISEE.hpp"
#include "../sigma_form_area_q62.hpp"
#include "../right_triangle_f123_original.hpp"
#include "../sigma_f_redaxualchoice.hpp"
#include "../four_pyramid_reduxualchoice.hpp"
#include "../u_circle_fit.hpp"
#include "../xdr_rdx_fold_tork.hpp"
#include "../minza_direct_ping_bidi.hpp"
#include "../minza_direct_ping_tridi.hpp"
namespace GLONASS::FEARYAMID_QUALIFICATION {
namespace A=ALLISEE;
namespace S=A::S;
namespace G=::swe::u_circle_fit;
namespace F=::swe::minza_direct_ping_bidi;
namespace T=::swe::minza_direct_ping_tridi;
namespace X=::swe::xdr_rdx_fold_tork;
using U=A::U;
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_FOLD_VERIFIED=false,RELEASE_HOLD=true;
// Verify the existing 11-axis partition, not a new database layout.
constexpr bool axis_partition() noexcept {
 unsigned seen[11]{};
 for(unsigned p=0;p<5;++p){
  if(!A::COUNT[p]||A::COUNT[p]>3)return false;
  for(unsigned i=0;i<A::COUNT[p];++i){
   unsigned d=A::AXIS[p][i];if(d>=11)return false;++seen[d];
  }
 }
 for(unsigned n:seen)if(n!=1)return false;
 return true;
}
struct RECORD {
 A::FRAME presentation{};
 F::DirectFold fold{};
 X::Envelope head{},tail{};
 T::Triple edges{};
};
// Geometry and data remain distinct; no inferred mapping between axes and faces.
constexpr bool verify(const RECORD& r,const S::ROW& row,U snapshot,U revision,
 A::T::CLOCK clock,U clock_source) noexcept {
 return axis_partition()&&A::verify(r.presentation,row,snapshot,revision,clock,clock_source)&&
 G::VALIDATE_NINE()&&G::SUM_NINE_DOUBLE_AREA()==7200&&F::PING(r.fold)&&
 X::PING_HEAD(r.head)&&X::PING_TAIL(r.tail)&&
 r.head.original.value==r.fold.ad_folded&&r.tail.original.value==r.fold.cd_folded&&
 T::PING_CANONICAL(r.edges);
}
constexpr bool regression() noexcept {
 S::ROW row{{1,2,3,4,5},6,7,8,-9,10,11,true};
 A::T::CLOCK clock{12,13};RECORD r{};
 if(!A::present(row,14,15,clock,16,r.presentation))return false;
 r.fold=F::MINZA_TO_PING();r.head=X::HEAD(r.fold.ad_folded);
 r.tail=X::TAIL(r.fold.cd_folded);r.edges=T::ORIGINAL;
 if(!verify(r,row,14,15,clock,16))return false;
 auto bad=r;bad.presentation.face[5].lane[0]++;
 if(verify(bad,row,14,15,clock,16))return false;
 bad=r;bad.presentation.face[0].lane[0]++;
 if(verify(bad,row,14,15,clock,16))return false;
 bad=r;bad.head=r.tail;if(verify(bad,row,14,15,clock,16))return false;
 bad=r;bad.fold.cd_folded=bad.fold.ad_folded;if(verify(bad,row,14,15,clock,16))return false;
 bad=r;bad.edges=T::TRIDI(r.edges);if(verify(bad,row,14,15,clock,16))return false;
 S::I::WITNESS w[7]{};
 for(auto& v:w)v={true,true};
 A::BLOB_VIEW blob{{1,2,3,4,5,8,0,A::VALUE::PRESENT},nullptr};
 if(A::admit(blob,w)!=A::STATUS::READY)return false;
 blob.type.value=A::VALUE::SQL_NULL;if(A::admit(blob,w)!=A::STATUS::HOLD)return false;
 blob.type.value=A::VALUE::MISSING;if(A::admit(blob,w)!=A::STATUS::HOLD)return false;
 blob.type.value=A::VALUE::PRESENT;w[6].present=false;
 if(A::admit(blob,w)!=A::STATUS::HOLD)return false;
 w[6]={true,false};return A::admit(blob,w)==A::STATUS::CONTRADICTED;
}
static_assert(axis_partition());
static_assert(regression());
}
