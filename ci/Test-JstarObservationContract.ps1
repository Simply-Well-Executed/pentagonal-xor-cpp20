# SPDX-License-Identifier: 0BSD
# Synthetic evidence only; never launches an executable.
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'JstarObservationContract.ps1')
function New-Observation([int]$pidValue=42,[string]$birth='2026-12-11T12:00:00.0000000+00:00',[string]$image='',[string]$scope='build_descendant',[int]$parent=7,[string]$name='cl.exe'){
    [pscustomobject]@{pid=$pidValue;created_utc=$birth;name=$name;parent_pid=$parent;scope=$scope;executable_path=$image;executable_path_source=if($image){'CIM_PROCESS_EXECUTABLE_PATH'}else{'UNVERIFIED'};observation_count=1;command_line=''}
}
function Assert-Fixture([bool]$condition,[string]$label){
    if(-not $condition){throw ('JSTAR_REGRESSION|HOLD|'+$label)}
    Write-Host ('JSTAR_REGRESSION|PASS|'+$label)
}
$e=[Collections.Generic.List[string]]::new()
$a=New-Observation
$b=New-Observation -birth '2026-12-11T12:00:01.0000000+00:00' -image 'C:\VS\cl.exe'
Assert-Fixture ((Get-JstarObservationKey $a) -cne (Get-JstarObservationKey $b)) 'PID_REUSE_DISTINCT'
Merge-JstarObservation $a $b $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('contradictory_process_identity|') -and $a.executable_path -ceq '') 'PID_REUSE_NO_ENRICHMENT'
$e.Clear()
$b=New-Observation -birth '2026-12-11T04:00:00.0000000-08:00' -image 'C:\VS\cl.exe' -name 'CL.EXE'
Assert-Fixture ((Get-JstarObservationKey $a) -ceq (Get-JstarObservationKey $b)) 'UTC_AND_NAME_CANONICAL'
Merge-JstarObservation $a $b $e
Assert-Fixture ($e.Count -eq 0 -and $a.executable_path -ceq 'C:\VS\cl.exe' -and $a.observation_count -eq 2) 'REPEATED_OBSERVATION_ENRICHES'
Merge-JstarObservation $a (New-Observation -scope 'host_sample') $e
Assert-Fixture ($e.Count -eq 0 -and $a.scope -ceq 'build_descendant' -and $a.executable_path -ceq 'C:\VS\cl.exe') 'MISSING_REPEAT_NO_ERASURE_OR_DOWNGRADE'
Merge-JstarObservation $a (New-Observation -image 'D:\Other\cl.exe') $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('contradictory_process_image|') -and $a.executable_path -ceq 'C:\VS\cl.exe') 'CONFLICTING_IMAGE_HOLD'
$e.Clear()
Merge-JstarObservation $a (New-Observation -parent 99 -image 'C:\VS\cl.exe') $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('contradictory_process_parent|') -and $a.parent_pid -eq 7) 'CONFLICTING_PARENT_HOLD'
$e.Clear()
Assert-JstarObservationCustody (New-Observation) $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('unverifiable_build_descendant_executable_path|')) 'MISSING_PATH_HOLD'
$e.Clear()
Assert-JstarObservationCustody (New-Observation -birth 'UNAVAILABLE' -image 'C:\VS\cl.exe') $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('unverifiable_process_birth|')) 'MISSING_BIRTH_HOLD'
$e.Clear()
$h=New-Observation -scope 'host_sample'
Merge-JstarObservation $h (New-Observation -image 'C:\VS\cl.exe') $e
Assert-Fixture ($e.Count -eq 0 -and $h.scope -ceq 'build_descendant') 'HOST_TO_BUILD_PROMOTION'
$e.Clear()
Merge-JstarObservation $h (New-Observation -scope 'build_root' -image 'C:\VS\cl.exe') $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('contradictory_process_scope|')) 'CONFLICTING_SCOPE_HOLD'
$e.Clear()
Assert-JstarObservationCustody $a $e
Assert-Fixture ($e.Count -eq 0) 'ENRICHED_RECORD_PATH_GATE'

# Early live-path evidence uses the same identity and conflict contract.
$e.Clear()
$early=New-Observation -scope 'host_sample' -image 'C:\VS\cl.exe'
$early.executable_path_source='LIVE_PROCESS_PID_BIRTH_NAME_VERIFIED'
$missing=New-Observation
Merge-JstarObservation $early $missing $e
Assert-JstarObservationCustody $early $e
Assert-Fixture ($e.Count -eq 0 -and $early.scope -ceq 'build_descendant' -and $early.executable_path_source -ceq 'LIVE_PROCESS_PID_BIRTH_NAME_VERIFIED') 'EARLY_PATH_RETAINED_ON_ANCESTRY_PROMOTION'
$e.Clear()
$late=New-Observation -birth '2026-12-11T12:00:02.0000000+00:00'
Merge-JstarObservation $late $early $e
Assert-Fixture ($e.Count -eq 1 -and $late.executable_path -ceq '') 'EARLY_PATH_NOT_REUSED_FOR_NEW_BIRTH'
$e.Clear()
Merge-JstarObservation $early (New-Observation -image 'D:\Other\cl.exe') $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('contradictory_process_image|') -and $early.executable_path -ceq 'C:\VS\cl.exe') 'EARLY_PATH_CONFLICT_HOLD'
$e.Clear()
$absent=New-Observation
Merge-JstarObservation $absent (New-Observation) $e
Assert-JstarObservationCustody $absent $e
Assert-Fixture ($e.Count -eq 1 -and $e[0].StartsWith('unverifiable_build_descendant_executable_path|')) 'REPEATED_MISSING_PATH_REMAINS_HOLD'

Write-Host 'JSTAR_REGRESSION|SYNTHETIC_FIXTURES=16|RELEASE=HOLD'
