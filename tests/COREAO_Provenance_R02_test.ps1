# SPDX-License-Identifier: 0BSD
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot '../ci/Coreao-Provenance-R02.ps1')
function Must-Reject([scriptblock]$Action){
 $rejected=$false
 try { & $Action | Out-Null } catch { $rejected=$true }
 if(!$rejected){throw 'COREAO_FIXTURE|FAIL|EXPECTED_REJECTION'}
}
foreach($bad in @('430 429','431 430 429','0','0431','+431','431 ', "431`n",'')){
 Must-Reject { Assert-CoreaoDecimal $bad 'PR_NUMBER' }
}
Must-Reject { Get-CoreaoPrScalar @(431,430,429) }
Must-Reject { Get-CoreaoPrScalar '431' }
Must-Reject { Get-CoreaoPrScalar 0 }
if((Get-CoreaoPrScalar 431) -cne '431'){throw 'COREAO_FIXTURE|FAIL|SCALAR'}
$repo='Simply-Well-Executed/pentagonal-xor-cpp20'
$head='0e1146a56f5d194e11786f3fa9182a6865eb478f'
$branch='glonass-lot15-fearmyid-reconstruction'
$item=[pscustomobject]@{number=431;state='open';head=[pscustomobject]@{sha=$head;ref=$branch;repo=[pscustomobject]@{full_name=$repo}};base=[pscustomobject]@{repo=[pscustomobject]@{full_name=$repo}}}
if((Get-CoreaoCandidateBinding @($item) $repo $branch $head) -cne '431'){throw 'COREAO_FIXTURE|FAIL|MATCH'}
# Explicit arrays preserve shape without relying on pipeline enumeration.
$flat=[object[]]@($item)
$wrapped=[object[]]::new(1)
$wrapped[0]=$flat
if((Get-CoreaoCandidateBinding $wrapped $repo $branch $head) -cne '431'){
 throw 'COREAO_FIXTURE|FAIL|SINGLE_WRAPPER'
}
$deep=[object[]]::new(1)
$deep[0]=$wrapped
Must-Reject { Get-CoreaoCandidateBinding $deep $repo $branch $head }
$mixed=[object[]]::new(2)
$mixed[0]=$flat
$mixed[1]=$item
Must-Reject { Get-CoreaoCandidateBinding $mixed $repo $branch $head }
$duplicate=[object[]]::new(1)
$duplicate[0]=[object[]]@($item,$item)
Must-Reject { Get-CoreaoCandidateBinding $duplicate $repo $branch $head }
$page=[object[]]::new(1)
$page[0]=[object[]]::new(100)
Must-Reject { Get-CoreaoCandidateBinding $page $repo $branch $head }
Must-Reject { Get-CoreaoCandidateBinding @($item) $repo $branch ('a'*40) }
Must-Reject { Get-CoreaoCandidateBinding @($item,$item) $repo $branch $head }
Must-Reject { Get-CoreaoCandidateBinding @() $repo $branch $head }
$item.number=@(431,430,429)
Must-Reject { Get-CoreaoCandidateBinding @($item) $repo $branch $head }
$item.number=431
$a=Get-CoreaoBindingText '431' $repo ('refs/heads/'+$branch) $head '48484389213' 'standardizer' '1'
$b=Get-CoreaoBindingText '430' $repo ('refs/heads/'+$branch) $head '48484389213' 'standardizer' '1'
$c=Get-CoreaoBindingText '431' $repo ('refs/heads/'+$branch) $head '48484389213' 'standardizer' '2'
Must-Reject { Assert-CoreaoBindingReadback $a $b }
Assert-CoreaoBindingReadback $a $a
$d='0b8ab6e7a5007ff639dfaebba970d0ed45dee8409ac21070e2def95a69ad5adb'
$x=Get-CoreaoProvenance $a $d $d $d $d $d
$y=Get-CoreaoProvenance $b $d $d $d $d $d
$z=Get-CoreaoProvenance $c $d $d $d $d $d
if($x.Digest -ceq $y.Digest -or $x.Digest -ceq $z.Digest){throw 'COREAO_FIXTURE|FAIL|PROVENANCE_DISTINCTION'}
Write-Host 'COREAO_FIXTURE|PASS|SCALAR_AND_PROVENANCE|RELEASE=HOLD'
