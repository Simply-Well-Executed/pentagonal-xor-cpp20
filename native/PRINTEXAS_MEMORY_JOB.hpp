// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_MEMORY_ADMISSION.hpp"
namespace PRINTEXAS::MEMORY_ADMISSION {
// Optional host-owned job object. Limit is committed memory charged to
// assigned processes, not resident RAM or memory in external WIA services.
// No process creation, automatic assignment, breakaway or kill-on-close.
class JOB_LIMIT {
 HANDLE job_{};
 bool configuration() const noexcept {
  if(!job_)return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION v{};
  if(!QueryInformationJobObject(job_,JobObjectExtendedLimitInformation,&v,sizeof(v),nullptr))return false;
  constexpr DWORD flags=JOB_OBJECT_LIMIT_JOB_MEMORY|JOB_OBJECT_LIMIT_PROCESS_MEMORY;
  return (v.BasicLimitInformation.LimitFlags&flags)==flags&&
   !(v.BasicLimitInformation.LimitFlags&(JOB_OBJECT_LIMIT_BREAKAWAY_OK|JOB_OBJECT_LIMIT_SILENT_BREAKAWAY_OK))&&
   v.JobMemoryLimit==LIMIT&&v.ProcessMemoryLimit==LIMIT;
 }
public:
 JOB_LIMIT()=default;JOB_LIMIT(const JOB_LIMIT&)=delete;JOB_LIMIT& operator=(const JOB_LIMIT&)=delete;
 ~JOB_LIMIT(){if(job_)CloseHandle(job_);}
 bool create() noexcept {
  if(job_||sizeof(SIZE_T)<8)return false;
  SYSTEM_INFO info{};GetSystemInfo(&info);if(info.dwPageSize!=PAGE)return false;
  HANDLE h=CreateJobObjectW(nullptr,nullptr);if(!h)return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION v{};
  v.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_JOB_MEMORY|JOB_OBJECT_LIMIT_PROCESS_MEMORY;
  v.JobMemoryLimit=static_cast<SIZE_T>(LIMIT);v.ProcessMemoryLimit=static_cast<SIZE_T>(LIMIT);
  if(!SetInformationJobObject(h,JobObjectExtendedLimitInformation,&v,sizeof(v))){CloseHandle(h);return false;}
  job_=h;
  if(!configuration()){CloseHandle(job_);job_=nullptr;return false;}
  return true;
 }
 bool configured() const noexcept{return configuration();}
 // Caller explicitly supplies a suspended worker with adequate rights.
 // Existing job membership or policy may reject assignment. A false result
 // is not permission to resume the worker. No fixture invokes this method.
 bool assign_worker(HANDLE process) noexcept {
  if(!process||process==INVALID_HANDLE_VALUE||!configuration())return false;
  if(GetProcessId(process)==0||GetProcessId(process)==GetCurrentProcessId())return false;
  if(!AssignProcessToJobObject(job_,process))return false;
  BOOL member=FALSE;
  return IsProcessInJob(process,job_,&member)&&member&&configuration();
 }
};
inline constexpr bool JOB_RUNTIME_QUALIFIED=false;
}
