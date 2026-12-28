<#
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
#>
# Read only. Inspect the eight public requests, never a host manifest or a live lease.
[CmdletBinding()]
param()
Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'
if (!$IsWindows -or $PSVersionTable.PSEdition -cne 'Core' -or $PSVersionTable.PSVersion.ToString() -cne '7.7.0') {
    throw 'IDR S05 requires native Windows PowerShell Core 7.7.0'
}

$root = Split-Path -Parent $PSScriptRoot
$folder = 'docs/BLEEDING/IDR-R01/'
$requests = Join-Path $root ($folder + 'station-05')
$utf8 = [Text.UTF8Encoding]::new($false, $true)
# Author-side drift detection at f284303d. Never copy these values into an approval.
$reference = [ordered]@{
    'shared/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01.hpp' = '431cd72b4189d439ce6c2289a5a80b6f77f7f855246cf68fe31689ed7368bdd4'
    'tests/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01_test.cpp' = 'b2f15970a2d8e90e23c8772868912a4a796729e72588859f653d7283f2fc3d9d'
    'tests/BIOFIZZ_UNBLOCKEDNCHANGE_IDR_NATIVE_QUALIFICATION_R01_test.cpp' = 'af50d644f77a0771d0865d5579ac0f9976d9937f7b571c1859363333ab8c534b'
    'ci/Collect-IDRNativeQualificationR01.ps1' = 'b2a3cc41913b974c01aa50dc855cb828f0437f294e1458e796adfe0c1be44b36'
    'docs/BLEEDING/IDR-R01/approval-build.template.json' = '35164424326d3de4cbb76c79bddd4a671e266af753436bb8966e38ca0b433fc4'
    'docs/BLEEDING/IDR-R01/approval-run.template.json' = '772e39603a89d07bbfb622b6a3a84ebe336925fecbbaa7590e0491a2406dbe0e'
    'docs/BLEEDING/IDR-R01/approval.schema.json' = '19bb0225aa2d0f56912538c7f138887ec634f8af39a4c283bc657d5d02ada163'
    'docs/BLEEDING/IDR-R01/corpus.schema.json' = 'e44c40d5082cbb7544a4f1f5c9c6e774453bf29018d735d3f4a9813c6f6324b0'
    'docs/BLEEDING/IDR-R01/post-build-corpus.template.json' = 'dd8ca8d5795c08c72646f35702dc77274a2b6a502ebbf1114f1d8f6b6b81f508'
    'docs/BLEEDING/IDR-R01/tool-inventory.template.json' = '6ef89046f39bfd96d600568c6791e258be5b7c9da512e2a60ce73aabffc8c5af'
}
$inputText = @{}
foreach ($path in $reference.Keys) {
    $file = Get-Item -LiteralPath (Join-Path $root $path)
    if ($file.Length -gt 1048576) { throw "Oversize input $path" }
    $bytes = [IO.File]::ReadAllBytes($file.FullName)
    if ([Convert]::ToHexStringLower([Security.Cryptography.SHA256]::HashData($bytes)) -cne $reference[$path]) {
        throw "R01 input differs from frozen bytes at $path"
    }
    $inputText[$path] = $utf8.GetString($bytes)
}

function Assert-SchemaRejection([string]$Data, [string]$Rules, [string]$Label) {
    $issues = @()
    $valid = Test-Json -Json $Data -Schema $Rules -ErrorAction SilentlyContinue -ErrorVariable issues
    if ($valid -isnot [bool] -or $valid -or $issues.Count -eq 0) { throw "Expected schema rejection for $Label" }
    foreach ($issue in $issues) {
        if ($issue.FullyQualifiedErrorId -cne 'InvalidJsonAgainstSchemaDetailed,Microsoft.PowerShell.Commands.TestJsonCommand') {
            throw "Validator or input error for $Label"
        }
    }
}
function ConvertTo-StationJson($Value) {
    return ConvertTo-Json -InputObject $Value -Depth 9 -WarningAction Stop -Compress
}

# Parse syntax as inert text. No dot sourcing, evaluation, calls to the broker or launches.
$tokens = $null
$parseErrors = $null
$null = [Management.Automation.Language.Parser]::ParseInput(
    $inputText['ci/Collect-IDRNativeQualificationR01.ps1'], [ref]$tokens, [ref]$parseErrors)
if ($parseErrors.Count -ne 0) { throw 'Collector has syntax errors' }

$approval = $inputText[$folder + 'approval.schema.json']
$corpus = $inputText[$folder + 'corpus.schema.json']
$shape = ConvertFrom-Json -InputObject $approval -AsHashtable -Depth 9
# Exercise the two actual cross-field conditions in isolation without inventing valid pins.
$conditions = ConvertTo-StationJson ([ordered]@{'$schema'=$shape['$schema']; allOf=$shape.allOf})
foreach ($phase in @('build','run')) {
    Assert-SchemaRejection $inputText[$folder + "approval-$phase.template.json"] $approval $phase
}
Assert-SchemaRejection $inputText[$folder + 'tool-inventory.template.json'] $approval 'inventory as approval'
$examples = $inputText[$folder + 'post-build-corpus.template.json']
Assert-SchemaRejection $examples $corpus 'incomplete post-build template'
$basis = ConvertFrom-Json -InputObject $examples -AsHashtable -Depth 9
$complete = @($basis.cases | Where-Object { $null -ne $_.expected_exit })
if ($complete.Count -ne 42 -or $basis.cases.Count -ne 44) { throw 'Reference case population changed' }
$projection = ConvertTo-StationJson ([ordered]@{schema=$basis.schema; cohort='R01-ANALYSIS-ONLY'; cases=$complete})
if (!(Test-Json -Json $projection -Schema $corpus)) { throw 'Reference case shape rejected' }

$names = @(Get-ChildItem -LiteralPath $requests -Force -File -Filter '*.request.json' | Select-Object -ExpandProperty Name)
if ($names.Count -ne 8) { throw 'Expected exactly eight station 05 requests' }
$targets = [ordered]@{
    x86   = @{ shell='x86'; machine='014C'; magic='010B' }
    AMD64 = @{ shell='x64'; machine='8664'; magic='020B' }
}
foreach ($arch in $targets.Keys) {
    $target = $targets[$arch]
    foreach ($opt in @('O2','Od')) {
        foreach ($phase in @('Build','Run')) {
            $id = "IDR-S05-R01-$arch-$opt-$phase"
            $name = "$arch-$opt-$phase.request.json"
            if ($names -cnotcontains $name) { throw "Missing request $name" }
            $item = Get-Item -LiteralPath (Join-Path $requests $name)
            if ($item.Length -gt 1048576) { throw "Oversize request $name" }
            $data = $utf8.GetString([IO.File]::ReadAllBytes($item.FullName))

            # Derive only the proposed public fields. Exact comparison retains all nulls,
            # including missing authority, and rejects extra or repeated JSON keys.
            $original = $inputText[$folder + 'approval-' + $phase.ToLowerInvariant() + '.template.json']
            $draft = ConvertFrom-Json -InputObject $original -AsHashtable -Depth 9
            $draft.architecture = $arch
            $draft.optimization = $opt
            $draft.run_id = $id + '-01'
            $draft.environment.VSCMD_ARG_TGT_ARCH = $target.shell
            $review = [ordered]@{
                request_id=$id
                entry_head='f284303dd80ddacb03ac0a305e9291da041839ca'
                use=$(if ($opt -ceq 'O2') {'OPTIMIZED'} else {'DIAGNOSTIC_ONLY'})
                expected_machine=$target.machine
                expected_magic=$target.magic
                decision='PENDING'
                authority_evidence_ref=$null
                reviewed_utc=$null
                source_and_inventory_review_ref=$null
                supervisor_and_broker_review_ref=$null
                lease_and_peak_review_ref=$null
                findings_and_dissent_ref=$null
            }
            if ($phase -ceq 'Run') {
                $review['build_request_id'] = "IDR-S05-R01-$arch-$opt-Build"
                $review['actual_build_run_id'] = $null
                $review['reviewed_build_receipt_ref'] = $null
                $review['postbuild_freeze_ref'] = $null
                $review['independent_oracle_ref'] = $null
            }
            $draft._template['review'] = $review
            $expected = ConvertTo-Json -InputObject $draft -Depth 9 -WarningAction Stop
            # Format only the generated expectation. Never normalize the retained input.
            $expected = $expected.Replace([Environment]::NewLine, [string][char]10) + [char]10
            if (![string]::Equals($data, $expected, [StringComparison]::Ordinal)) { throw "Request differs at $id" }
            Assert-SchemaRejection $data $approval $id
            if (!(Test-Json -Json $data -Schema $conditions)) { throw "Wrong target or phase at $id" }

            $wrong = ConvertFrom-Json -InputObject $data -AsHashtable -Depth 9
            $wrong.environment.VSCMD_ARG_TGT_ARCH = if ($arch -ceq 'x86') {'x64'} else {'x86'}
            Assert-SchemaRejection (ConvertTo-StationJson $wrong) $conditions "$id target"
            $wrong.environment.VSCMD_ARG_TGT_ARCH = $target.shell
            $wrong.phase = if ($phase -ceq 'Build') {'Run'} else {'Build'}
            Assert-SchemaRejection (ConvertTo-StationJson $wrong) $conditions "$id phase"
            Write-Output "$id | REQUEST_MATCH | WIRE_REJECTED | DECISION_PENDING"
        }
    }
}
Write-Output 'IDR S05 | 8 requests | 0 approvals | native NOT_TESTED | release HOLD'
