# Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$RepositoryRoot,
    [string]$TrunkRef='refs/heads/main',
    [string]$BranchPrefix='refs/heads/'
)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath $RepositoryRoot).ProviderPath
if($BranchPrefix -notin @('refs/heads/','refs/remotes/origin/')) {
    throw 'TREE_PLI|HOLD|unsupported_ref_namespace'
}
function Git-Read([string[]]$Arguments,[int[]]$Allowed=@(0)) {
    $p=[Diagnostics.ProcessStartInfo]::new()
    $p.FileName='git'
    $p.UseShellExecute=$false
    $p.RedirectStandardOutput=$true
    $p.RedirectStandardError=$true
    $p.Environment['GIT_OPTIONAL_LOCKS']='0'
    $p.Environment['GIT_NO_REPLACE_OBJECTS']='1'
    $p.Environment['GIT_NO_LAZY_FETCH']='1'
    $p.ArgumentList.Add('-C')
    $p.ArgumentList.Add($root)
    foreach($arg in $Arguments){$p.ArgumentList.Add($arg)}
    $proc=[Diagnostics.Process]::Start($p)
    try {
        $outTask=$proc.StandardOutput.ReadToEndAsync()
        $errTask=$proc.StandardError.ReadToEndAsync()
        $proc.WaitForExit()
        $stdout=$outTask.GetAwaiter().GetResult()
        $stderr=$errTask.GetAwaiter().GetResult()
        if($proc.ExitCode -notin $Allowed){throw ('TREE_PLI|HOLD|git_exit='+$proc.ExitCode+'|'+$stderr)}
        [pscustomobject]@{Code=$proc.ExitCode;Out=$stdout}
    } finally {$proc.Dispose()}
}
if((Git-Read @('rev-parse','--is-shallow-repository')).Out.Trim() -ne 'false'){
    throw 'TREE_PLI|HOLD|shallow_history'
}
$trunk=(Git-Read @('rev-parse','--verify','--end-of-options',($TrunkRef+'^{commit}'))).Out.Trim()
$refs=(Git-Read @('for-each-ref','--sort=refname','--format=%(refname)%09%(objectname)%09%(symref)',$BranchPrefix)).Out
$rows=@(foreach($line in ($refs -split "\r?\n")){
    if(!$line){continue}
    $parts=$line.Split([char]9)
    if($parts.Length -ne 3){throw 'TREE_PLI|HOLD|ref_schema'}
    $ref=$parts[0];$tip=$parts[1]
    if($parts[2] -or $ref -ceq $TrunkRef){continue}
    $ancestor=(Git-Read @('merge-base','--is-ancestor',$tip,$trunk) @(0,1)).Code -eq 0
    $bases=(Git-Read @('merge-base','--all',$trunk,$tip) @(0,1)).Out.Trim()
    $counts=(Git-Read @('rev-list','--left-right','--count',($trunk+'...'+$tip))).Out.Trim() -split '\s+'
    $delta=(Git-Read @('diff','--no-ext-diff','--no-textconv','--name-status','--no-renames',$tip,$trunk,'--')).Out
    $exchange=(Git-Read @('log','--left-right','--cherry-mark','--format=%m %H',($trunk+'...'+$tip))).Out
    $dependents=(Git-Read @('for-each-ref','--contains='+$tip,'--format=%(refname)','refs/heads/','refs/remotes/','refs/tags/')).Out
    $treeTip=(Git-Read @('rev-parse',($tip+'^{tree}'))).Out.Trim()
    $treeMain=(Git-Read @('rev-parse',($trunk+'^{tree}'))).Out.Trim()
    [pscustomobject]@{
        Ref=$ref;Tip=$tip;Trunk=$trunk;MergeBases=$bases
        Ahead=[long]$counts[1];Behind=[long]$counts[0];Ancestor=$ancestor
        TreeEqual=($treeTip -ceq $treeMain);TipTree=$treeTip;TrunkTree=$treeMain
        EndpointDelta=$delta;ExchangeEvidence=$exchange;ContainingRefs=$dependents
        RootGate=if($bases){'EVIDENCE'}else{'HOLD'}
        TrunkGate=if($ancestor){'ANCESTRY_PASS'}else{'HOLD'}
        LeafGate=if($treeTip -ceq $treeMain){'ENDPOINT_IDENTICAL'}else{'REVIEW'}
        StemGate='REVIEW_EXTERNAL_AND_BUILD_DEPENDENCIES'
        ExchangeGate='REVIEW';PolarityGate='REVIEW';TsarGate='REVIEW'
        PenceGate='REVIEW';DekatanaGate='NOT_RUN';PruneGate='HOLD'
    }
})
if((Git-Read @('rev-parse','--verify','--end-of-options',($TrunkRef+'^{commit}'))).Out.Trim() -cne $trunk){
    throw 'TREE_PLI|HOLD|trunk_moved'
}
if((Git-Read @('for-each-ref','--sort=refname','--format=%(refname)%09%(objectname)%09%(symref)',$BranchPrefix)).Out -cne $refs){
    throw 'TREE_PLI|HOLD|refs_moved'
}
[pscustomobject]@{Protocol='TREE_PLI/1';TrunkRef=$TrunkRef;Trunk=$trunk;Rows=$rows;DeletionAuthorized=$false} |
    ConvertTo-Json -Depth 9 -WarningAction Stop
