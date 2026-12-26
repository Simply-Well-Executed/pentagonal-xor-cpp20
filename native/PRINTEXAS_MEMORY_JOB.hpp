// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_MEMORY_ADMISSION.hpp"
namespace PRINTEXAS::MEMORY_ADMISSION {
// Optional host-owned job object. Limit is committed memory charged to
// assigned processes, not resident RAM or memory in external WIA services.
// No process creation, automatic assignment, breakaway or kill-on-close.
class JOB_LIMIT {
 HANDLE job_{};U limit_{},process_limit_{};
 bool configuration() const noexcept {
  if(!job_)return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION v{};
  if(!QueryInformationJobObject(job_,JobObjectExtendedLimitInformation,&v,sizeof(v),nullptr))return false;
  constexpr DWORD flags=JOB_OBJECT_LIMIT_JOB_MEMORY|JOB_OBJECT_LIMIT_PROCESS_MEMORY;
  return (v.BasicLimitInformation.LimitFlags&flags)==flags&&
   !(v.BasicLimitInformation.LimitFlags&(JOB_OBJECT_LIMIT_BREAKAWAY_OK|JOB_OBJECT_LIMIT_SILENT_BREAKAWAY_OK))&&
   limit_&&limit_<=LIMIT&&process_limit_&&process_limit_<=LIMIT&&
   v.JobMemoryLimit==limit_&&v.ProcessMemoryLimit==process_limit_;
 }
public:
 JOB_LIMIT()=default;JOB_LIMIT(const JOB_LIMIT&)=delete;JOB_LIMIT& operator=(const JOB_LIMIT&)=delete;
 ~JOB_LIMIT(){if(job_)CloseHandle(job_);}
 bool create() noexcept {return create_bounded(LIMIT);}
 // Smaller explicit caps are allowed for qualification; never enlarge LIMIT.
 bool create_bounded(U bytes) noexcept {return create_bounded(bytes,bytes);}
 bool create_bounded(U bytes,U per_process) noexcept {
  if(job_||sizeof(SIZE_T)<8||!bytes||bytes>LIMIT||bytes%PAGE||!per_process||per_process>LIMIT||per_process%PAGE)return false;
  SYSTEM_INFO info{};GetSystemInfo(&info);if(info.dwPageSize!=PAGE)return false;
  HANDLE h=CreateJobObjectW(nullptr,nullptr);if(!h)return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION v{};
  v.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_JOB_MEMORY|JOB_OBJECT_LIMIT_PROCESS_MEMORY;
  v.JobMemoryLimit=static_cast<SIZE_T>(bytes);v.ProcessMemoryLimit=static_cast<SIZE_T>(per_process);
  if(!SetInformationJobObject(h,JobObjectExtendedLimitInformation,&v,sizeof(v))){CloseHandle(h);return false;}
  job_=h;limit_=bytes;process_limit_=per_process;
  if(!configuration()){CloseHandle(job_);job_=nullptr;limit_=process_limit_=0;return false;}
  return true;
 }
 bool configured() const noexcept{return configuration();}
 // Caller explicitly supplies a suspended worker with adequate rights.
 // Existing job membership or policy may reject assignment. A false result
 // is not permission to resume the worker. The isolated worker fixture exercises this API.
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
