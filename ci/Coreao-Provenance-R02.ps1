# SPDX-License-Identifier: 0BSD
# COREAO-PROVENANCE/2; separate from immutable arithmetic protocol /1.
function Assert-CoreaoDecimal {
 param([object]$Value,[string]$Field)
 if($Value -isnot [string] -or $Value -cnotmatch '\A[1-9][0-9]*\z'){
  throw ('STANDARDIZER|HOLD|NON_SCALAR_'+$Field)
 }
}
function Get-CoreaoPrScalar {
 param([object]$Value)
 if($Value -isnot [int] -and $Value -isnot [long]){
  throw 'STANDARDIZER|HOLD|PR_NUMBER_NOT_SCALAR_INTEGER'
 }
 if($Value -le 0){throw 'STANDARDIZER|HOLD|PR_NUMBER_NOT_POSITIVE'}
 $s=$Value.ToString([Globalization.CultureInfo]::InvariantCulture)
 Assert-CoreaoDecimal $s 'PR_NUMBER'
 return $s
}
function Get-CoreaoCandidateBinding {
 param([object]$Open,[string]$Repo,[string]$Branch,[string]$Head)
 # Accept only the single outer array wrapper produced by the REST caller.
 # Do not recursively flatten mixed or deeper collections.
 $items=$Open
 if($Open -is [array] -and $Open.Rank -eq 1 -and
    $Open.Length -eq 1 -and $Open[0] -is [array]){
  $items=$Open[0]
 }
 if($items -is [array] -and ($items.Rank -ne 1 -or $items.Length -ge 100)){
  throw 'STANDARDIZER|HOLD|PR_LIST_SHAPE_OR_PAGINATION_REQUIRED'
 }
 $matches=[Collections.Generic.List[object]]::new()
 foreach($item in $items){
  if($null -eq $item -or $item -is [array] -or $item -isnot [pscustomobject]){
   throw 'STANDARDIZER|HOLD|MALFORMED_PR_ITEM'
  }
  if($item.head.sha -isnot [string] -or $item.head.ref -isnot [string] -or
     $item.head.repo.full_name -isnot [string] -or
     $item.base.repo.full_name -isnot [string] -or $item.state -isnot [string]){
   throw 'STANDARDIZER|HOLD|MALFORMED_PR_BINDING'
  }
  if($item.head.sha -ceq $Head -and $item.head.ref -ceq $Branch -and
     $item.head.repo.full_name -ceq $Repo -and $item.base.repo.full_name -ceq $Repo -and
     $item.state -ceq 'open'){ $matches.Add($item) }
 }
 if($matches.Count -ne 1){throw 'STANDARDIZER|HOLD|PR_BRANCH_NOT_UNIQUE'}
 return (Get-CoreaoPrScalar $matches[0].number)
}
function Get-CoreaoBindingText {
 param([object]$Pr,[string]$Repo,[string]$Ref,[string]$Head,
       [object]$Run,[object]$Job,[object]$Attempt)
 Assert-CoreaoDecimal $Pr 'PR_NUMBER'
 Assert-CoreaoDecimal $Run 'RUN_ID'
 Assert-CoreaoDecimal $Attempt 'RUN_ATTEMPT'
 if($Repo -cnotmatch '\A[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+\z' -or
    $Ref -cnotmatch '\Arefs/heads/[!-~]+\z' -or
    $Head -cnotmatch '\A[0-9a-f]{40}\z' -or
    $Job -isnot [string] -or $Job -cnotmatch '\A[A-Za-z0-9_-]+\z'){
  throw 'STANDARDIZER|HOLD|INVALID_BINDING_FIELD'
 }
 return ([string]::Join([string][char]9,@('COREAO-PROVENANCE/2',$Repo,$Ref,$Pr,$Head,$Run,$Job,$Attempt)))
}
function Assert-CoreaoBindingReadback {
 param([object]$Persisted,[object]$Expected)
 if($Persisted -isnot [string] -or $Expected -isnot [string] -or
    $Persisted -cne $Expected){throw 'STANDARDIZER|HOLD|BINDING_READBACK_MISMATCH'}
}
function Get-CoreaoProvenance {
 param([string]$Binding,[string]$ArithmeticDigest,[string]$ScriptDigest,[string]$CmakeDigest,[string]$WorkflowDigest,[string]$HelperDigest)
 foreach($digest in @($ArithmeticDigest,$ScriptDigest,$CmakeDigest,$WorkflowDigest,$HelperDigest)){
  if($digest -cnotmatch '\A[0-9a-f]{64}\z'){throw 'STANDARDIZER|HOLD|INVALID_DIGEST'}
 }
 $payload=$Binding+[char]9+$ArithmeticDigest+[char]9+$ScriptDigest+[char]9+$CmakeDigest+[char]9+$WorkflowDigest+[char]9+$HelperDigest+[char]10
 $utf8=[Text.UTF8Encoding]::new($false,$true)
 $hash=[Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($utf8.GetBytes($payload))).ToLowerInvariant()
 return [pscustomobject]@{Payload=$payload;Digest=$hash}
}
