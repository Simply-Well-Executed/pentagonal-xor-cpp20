# SPDX-License-Identifier: 0BSD
# Fiction-only local qualification. No downloads, workflow activation or foreign runtime.
[CmdletBinding()]
param([Parameter(Mandatory)][string]$RepositoryRoot,
      [Parameter(Mandatory)][string]$EvidenceDirectory)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
if($PSVersionTable.PSVersion.ToString() -cne '7.7.0'){throw 'HOLD: PowerShell 7.7.0 required'}
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
if(-not [IO.Directory]::Exists($root) -or (Test-Path -LiteralPath $out) -or
 $out.Equals($root,[StringComparison]::OrdinalIgnoreCase) -or
 $out.StartsWith($root.TrimEnd([char]92,[char]47)+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: fresh external evidence required'}
if(-not $IsWindows){throw 'HOLD: native Windows required'}
$cl=(Get-Command cl.exe -CommandType Application).Source
$paths=@('shared/BIOFIZZ_TRICENTENNIAL_FICTION.hpp','shared/BIOFIZZ_C7.h','tests/BIOFIZZ_C7_test.c','tests/BIOFIZZ_LADDERDI_test.cpp','docs/BIOFIZZ/BIOFIZZ_LADDERDI.xhtml','ci/Invoke-BiofizzLadderDi.ps1')
$hashes=@{}
foreach($p in $paths){$hashes[$p]=(Get-FileHash -LiteralPath (Join-Path $root $p) -Algorithm SHA256).Hash}
[void][IO.Directory]::CreateDirectory($out)
$rows=[Collections.Generic.List[string]]::new()
$rows.Add('classification=FICTION')
$rows.Add('release=HOLD')
$rows.Add('utc='+[DateTimeOffset]::UtcNow.ToString('yyyy-MM-ddTHH:mm:sszzz'))
$rows.Add('compiler='+$cl)
$rows.Add('compiler_sha256='+(Get-FileHash -LiteralPath $cl -Algorithm SHA256).Hash)
try {
 Push-Location -LiteralPath $out
 try {
  foreach($lane in @('C7','CPP20')){
   if($lane -eq 'C7'){$src=$paths[2];$flags=@('/TC','/std:c11')}else{$src=$paths[3];$flags=@('/TP','/std:c++20','/permissive-')}
   $exe=Join-Path $out ($lane+'.exe')
   & $cl /nologo /O2 /W4 @flags (Join-Path $root $src) ('/Fe:'+$exe) *> ($lane+'.compile.log')
   if($LASTEXITCODE -ne 0 -or -not (Test-Path -LiteralPath $exe)){throw "HOLD: $lane compile"}
   & $exe *> ($lane+'.run.log')
   $code=$LASTEXITCODE
   $rows.Add("$lane exit=$code")
   $rows.Add("$lane binary_sha256="+(Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash)
   if($code -ne 0){throw "HOLD: $lane regression"}
  }
 }finally{Pop-Location}
 # Independent script traversal witness.
 foreach($mode in @('UP','DOWN','LTR','RTL','CENTREX')){
  $ids=@(for($i=0;$i -lt 10;$i++){
   switch($mode){
    'DOWN'{9-$i}
    'RTL'{9-$i}
    'CENTREX'{if($i%2){5+[int][Math]::Floor($i/2)}else{4-[int][Math]::Floor($i/2)}}
    default{$i}
   }
  })
  if(@($ids|Sort-Object -Unique).Count -ne 10 -or ($ids|Measure-Object -Minimum).Minimum -ne 0 -or ($ids|Measure-Object -Maximum).Maximum -ne 9){throw 'HOLD: traversal'}
  $expected=switch($mode){'CENTREX'{'4 5 3 6 2 7 1 8 0 9'} 'DOWN'{'9 8 7 6 5 4 3 2 1 0'} 'RTL'{'9 8 7 6 5 4 3 2 1 0'} default{'0 1 2 3 4 5 6 7 8 9'}}
  if(($ids -join ' ') -cne $expected){throw 'HOLD: route order'}
  $rows.Add("$mode="+($ids -join ' '))
 }
 $settings=[Xml.XmlReaderSettings]::new()
 $settings.DtdProcessing=[Xml.DtdProcessing]::Ignore
 $settings.XmlResolver=$null
 $reader=[Xml.XmlReader]::Create((Join-Path $root $paths[4]),$settings)
 try{$doc=[Xml.XmlDocument]::new();$doc.XmlResolver=$null;$doc.Load($reader)}finally{$reader.Dispose()}
 if($doc.DocumentElement.LocalName -cne 'html' -or $doc.DocumentElement.NamespaceURI -cne 'http://www.w3.org/1999/xhtml'){throw 'HOLD: XHTML root'}
 $rows.Add('XHTML=XML_WELL_FORMED_ONLY;DTD_VALIDATION_NOT_RUN')
 foreach($p in $paths){if((Get-FileHash -LiteralPath (Join-Path $root $p) -Algorithm SHA256).Hash -cne $hashes[$p]){throw 'HOLD: source changed'};$rows.Add("$p SHA256="+$hashes[$p])}
 $rows.Add('result=SCOPED_FIXTURES_PASS')
} catch {$rows.Add('result=HOLD');$rows.Add($_.Exception.Message);throw}
finally{[IO.File]::WriteAllLines((Join-Path $out 'biofizz-receipt.txt'),$rows)}
