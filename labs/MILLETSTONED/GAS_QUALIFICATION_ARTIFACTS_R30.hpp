// SPDX-License-Identifier: 0BSD
#pragma once
#include "GAS_QUALIFICATION_R30_V02.hpp"
#include "../../native/PRINTEXAS_FART_INTENT.hpp"
namespace milletstoned::lot41::qualification::artifacts {
namespace V=qualification::v02;
namespace F=PRINTEXAS::FART_RX;
// Raw SHA-256 artifacts, not V01/V02 canonical manifest hashes.
// Explicit ordered roles; equal content is permitted but one live file
// cannot stand in for two separately retained artifact roles.
enum class Role:unsigned {
 source=0,toolchain,build_log,ctest_log,sdk,powershell,configure_log,
 model_exe,model_log,model_junit,custody_exe,custody_log,custody_junit,
 auxiliary_exe,auxiliary_log,auxiliary_junit,filesystem_exe,filesystem_log,filesystem_junit
};
inline constexpr unsigned COUNT=19;
inline constexpr U TOTAL_LIMIT=4ULL*1024*1024*1024;
static_assert(static_cast<unsigned>(Role::filesystem_junit)+1==COUNT);
struct Binding {Role role{};const wchar_t* path{};U length{};};
struct Plan {Binding entries[COUNT]{};U total_cap{};};
constexpr bool expected(const V::Evidence& e,Role role,Digest& out) noexcept {
 unsigned i=static_cast<unsigned>(role);
 if(i>=COUNT)return false;
 switch(role){
  case Role::source:out=e.original.source_manifest;break;
  case Role::toolchain:out=e.original.toolchain;break;
  case Role::build_log:out=e.original.build_log;break;
  case Role::ctest_log:out=e.original.ctest_log;break;
  case Role::sdk:out=e.sdk_manifest;break;
  case Role::powershell:out=e.powershell_binary;break;
  case Role::configure_log:out=e.configure_log;break;
  default:{
   const unsigned test=(i-7)/3,field=(i-7)%3;
   out=field==0?e.original.tests[test].executable:
       field==1?e.original.tests[test].log:e.tests[test].junit;
   break;
  }
 }
 return true;
}
// Fixed-drive absolute spelling is a screening check, not a proof of
// local ancestry. Caller must provide a trusted private local directory,
// no redirected/mounted/reparse ancestors, and serialized custody.
inline bool fixed_path(const wchar_t* p) noexcept {
 if(!F::local_path(p))return false;
 const wchar_t root[]={p[0],L':',L'\\',0};
 return GetDriveTypeW(root)==DRIVE_FIXED;
}
inline bool preflight(const V::Evidence& e,const Plan& p) noexcept {
 Digest d{};if(!V::manifest(e,d)||!p.total_cap||p.total_cap>TOTAL_LIMIT)return false;
 U total=0;
 for(unsigned i=0;i<COUNT;++i){
  const auto& a=p.entries[i];
  if(static_cast<unsigned>(a.role)!=i||!a.length||a.length>F::STREAM_LIMIT||
     a.length>p.total_cap-total||!fixed_path(a.path))return false;
  total+=a.length;
 }
 return true;
}
struct Handles {
 HANDLE files[COUNT]{};
 Handles()=default;
 Handles(const Handles&)=delete;
 Handles& operator=(const Handles&)=delete;
 ~Handles(){close();}
 bool close() noexcept {
  bool ok=true;
  for(auto& h:files)if(h){if(!CloseHandle(h))ok=false;h=nullptr;}
  return ok;
 }
};
inline bool distinct(const F::FILE_WITNESS& a,const F::FILE_WITNESS& b) noexcept {
 return a.volume!=b.volume||a.index_high!=b.index_high||a.index_low!=b.index_low;
}
// Independent byte readback only. Hold all ordinary read-sharing handles
// together throughout hashing, then release them. No execution proof,
// semantic parsing, production authentication, or acceptance authority.
inline bool verify(const V::Evidence& e,const Plan& p) noexcept {
 if(!preflight(e,p))return false;
 Handles held;
 for(unsigned i=0;i<COUNT;++i){
  HANDLE h=CreateFileW(p.entries[i].path,GENERIC_READ,FILE_SHARE_READ,nullptr,
   OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  held.files[i]=h;
 }
 F::FILE_WITNESS seen[COUNT]{};
 for(unsigned i=0;i<COUNT;++i){
  const auto& a=p.entries[i];auto& w=seen[i];Digest d{};
  if(!F::capture_witness(held.files[i],a.length,w)||w.length!=a.length||
     (!w.index_high&&!w.index_low)||!expected(e,a.role,d))return false;
  F::DIGEST raw{};for(unsigned j=0;j<32;++j)raw.value[j]=d.bytes[j];
  if(!F::equal_digest(raw,w.digest))return false;
  for(unsigned j=0;j<i;++j)if(!distinct(w,seen[j]))return false;
 }
 return held.close();
}
inline constexpr bool LOT42_AUTHORIZED=false,RELEASE_HOLD=true;
}
