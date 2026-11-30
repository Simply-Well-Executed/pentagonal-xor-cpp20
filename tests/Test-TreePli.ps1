# SPDX-License-Identifier: 0BSD
# Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
$fixture=Join-Path ([IO.Path]::GetTempPath()) ('tree-pli-'+[guid]::NewGuid().ToString('N'))
$tool=Join-Path (Split-Path -Parent $PSScriptRoot) 'tools/Invoke-TreePli.ps1'
function G([string[]]$Arguments) {
    & git -C $fixture @Arguments
    if($LASTEXITCODE -ne 0){throw 'fixture_git_failed'}
}
function Require([bool]$Condition,[string]$Reason) {
    if(!$Condition){throw ('TREE_PLI_TEST|FAIL|'+$Reason)}
}
[void][IO.Directory]::CreateDirectory($fixture)
try {
    G @('init','-q','-b','main')
    G @('config','user.name','TREE PLI fixture')
    G @('config','user.email','fixture@example.invalid')
    G @('commit','--allow-empty','-qm','root')
    G @('branch','ancestor')
    G @('branch','divergent')
    [IO.File]::WriteAllText((Join-Path $fixture 'main.txt'),'trunk')
    G @('add','main.txt')
    G @('commit','-qm','trunk')
    G @('branch','identical')
    G @('switch','-q','divergent')
    [IO.File]::WriteAllText((Join-Path $fixture 'side.txt'),'side')
    G @('add','side.txt')
    G @('commit','-qm','side')
    G @('switch','-q','main')
    $before=G @('show-ref')
    $json=& $tool -RepositoryRoot $fixture
    $report=$json | ConvertFrom-Json -Depth 9
    $after=G @('show-ref')
    Require (($before -join "`n") -ceq ($after -join "`n")) 'refs_changed'
    Require ($report.Rows.Count -eq 3) 'row_count'
    Require (!$report.DeletionAuthorized) 'deletion_authorized'
    $a=$report.Rows | Where-Object Ref -CEQ 'refs/heads/ancestor'
    $d=$report.Rows | Where-Object Ref -CEQ 'refs/heads/divergent'
    $i=$report.Rows | Where-Object Ref -CEQ 'refs/heads/identical'
    Require ($a.Ancestor -and $a.Ahead -eq 0 -and !$a.TreeEqual) 'ancestor'
    Require (!$d.Ancestor -and $d.Ahead -eq 1 -and $d.Behind -eq 1) 'divergent'
    Require ($i.TreeEqual -and $i.Ancestor) 'identical'
    foreach($row in $report.Rows){Require ($row.PruneGate -ceq 'HOLD') 'prune_gate'}
    'TREE_PLI_TEST|PASS'
} finally {
    Remove-Item -LiteralPath $fixture -Recurse -Force
}
