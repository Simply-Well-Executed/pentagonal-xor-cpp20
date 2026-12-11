# SPDX-License-Identifier: 0BSD
# Pure record reconciliation; no process launch, path discovery or trust inference.
function Get-JstarObservationKey($record){
    $birth=[string]$record.created_utc
    if($birth -cne 'UNAVAILABLE'){
        $birth=([DateTimeOffset]::Parse($birth,[Globalization.CultureInfo]::InvariantCulture)).ToUniversalTime().ToString('o')
    }
    return ([string]$record.pid)+'|'+$birth+'|'+([string]$record.name).ToLowerInvariant()
}
function Merge-JstarObservation($prior,$record,[Collections.Generic.List[string]]$errors){
    $key=Get-JstarObservationKey $record
    if($null -ne $prior -and (Get-JstarObservationKey $prior) -cne $key){
        $errors.Add('contradictory_process_identity|'+$key);return
    }
    if($null -eq $prior){throw 'JSTAR|HOLD|missing_prior_record'}
    if($prior.created_utc -ceq 'UNAVAILABLE'){
        if($record.scope -cne 'host_sample'){$errors.Add('unverifiable_process_birth|'+$key)}
        return
    }
    if($prior.parent_pid -ne $record.parent_pid){
        $errors.Add('contradictory_process_parent|'+$key);return
    }
    if($record.executable_path_source -cne 'UNVERIFIED'){
        if($prior.executable_path_source -ceq 'UNVERIFIED'){
            $prior.executable_path=$record.executable_path
            $prior.executable_path_source=$record.executable_path_source
        }elseif(-not [string]::Equals($prior.executable_path,$record.executable_path,[StringComparison]::OrdinalIgnoreCase)){
            $errors.Add('contradictory_process_image|'+$key)
        }
    }
    if($prior.scope -ceq 'host_sample'){$prior.scope=$record.scope}
    elseif($record.scope -cne 'host_sample' -and $prior.scope -cne $record.scope){
        $errors.Add('contradictory_process_scope|'+$key)
    }
    $prior.observation_count++
}
function Assert-JstarObservationCustody($record,[Collections.Generic.List[string]]$errors){
    if($record.scope -ceq 'host_sample'){return}
    if($record.created_utc -ceq 'UNAVAILABLE'){
        $errors.Add('unverifiable_process_birth|'+(Get-JstarObservationKey $record))
    }
    if([string]::IsNullOrWhiteSpace($record.executable_path) -or $record.executable_path_source -ceq 'UNVERIFIED'){
        $errors.Add(('unverifiable_build_descendant_executable_path|'+$record.name+'|'+$record.pid))
    }
}
