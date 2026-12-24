# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
[CmdletBinding()]
param([Parameter(Mandatory)][string]$RepositoryRoot,[Parameter(Mandatory)][string]$EvidenceDirectory)
Set-StrictMode -Version 2.0
$ErrorActionPreference='Stop'
if(-not $IsWindows -or $PSVersionTable.PSVersion.ToString() -cne '7.7.0'){throw 'HOLD: native Windows PowerShell 7.7.0 required'}
$root=[IO.Path]::GetFullPath($RepositoryRoot)
$out=[IO.Path]::GetFullPath($EvidenceDirectory)
if(-not [IO.Directory]::Exists($root) -or (Test-Path -LiteralPath $out) -or $out.Equals($root,[StringComparison]::OrdinalIgnoreCase) -or $out.StartsWith($root.TrimEnd([char]92,[char]47)+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){throw 'HOLD: fresh external evidence required'}
$cl=(Get-Command cl.exe -CommandType Application).Source
$paths=@('shared/BIOFIZZ_CROWN_R01.hpp','shared/BIOFIZZ_CROWN_C7_R01.h','tests/BIOFIZZ_CROWN_R01_test.cpp','tests/BIOFIZZ_CROWN_C7_R01_test.c','docs/BIOFIZZ/BIOFIZZ_CROWN_R01.xhtml','ci/Invoke-BiofizzCrownR01.ps1')
$hash=@{}
foreach($p in $paths){$hash[$p]=(Get-FileHash -LiteralPath (Join-Path $root $p) -Algorithm SHA256).Hash}
[void][IO.Directory]::CreateDirectory($out)
$lines=[Collections.Generic.List[string]]::new()
$lines.Add('release=HOLD')
$lines.Add('utc='+[DateTimeOffset]::UtcNow.ToString('yyyy-MM-ddTHH:mm:sszzz'))
$lines.Add('compiler='+$cl)
$lines.Add('compiler_sha256='+(Get-FileHash -LiteralPath $cl -Algorithm SHA256).Hash)
try{
 Push-Location -LiteralPath $out
 try{
  foreach($lane in @('C7','CPP20')){
   if($lane -eq 'C7'){$src=$paths[3];$flags=@('/TC','/std:c11')}else{$src=$paths[2];$flags=@('/TP','/std:c++20','/permissive-')}
   $exe=Join-Path $out ($lane+'.exe')
   & $cl /nologo /W4 /O2 @flags (Join-Path $root $src) ('/Fe:'+$exe) *> ($lane+'.compile.log')
   if($LASTEXITCODE -ne 0 -or -not (Test-Path -LiteralPath $exe)){throw "HOLD: $lane compile"}
   & $exe *> ($lane+'.run.log')
   $code=$LASTEXITCODE
   $lines.Add("$lane exit=$code")
   $lines.Add("$lane binary_sha256="+(Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash)
   if($code -ne 0){throw "HOLD: $lane regression"}
  }
 }finally{Pop-Location}
 $settings=[Xml.XmlReaderSettings]::new()
 $settings.DtdProcessing=[Xml.DtdProcessing]::Ignore
 $settings.XmlResolver=$null
 $reader=[Xml.XmlReader]::Create((Join-Path $root $paths[4]),$settings)
 try{$doc=[Xml.XmlDocument]::new();$doc.XmlResolver=$null;$doc.Load($reader)}finally{$reader.Dispose()}
 if($doc.DocumentElement.LocalName -cne 'html' -or $doc.DocumentElement.NamespaceURI -cne 'http://www.w3.org/1999/xhtml'){throw 'HOLD: XHTML root'}
 $ns=[Xml.XmlNamespaceManager]::new($doc.NameTable);$ns.AddNamespace('x','http://www.w3.org/1999/xhtml')
 $rows=$doc.SelectNodes('//x:tbody/x:tr',$ns)
 if($rows.Count -ne 16){throw 'HOLD: row count'}
 [long]$pv=0;[long]$cv=0;$on=$false
 for($i=0;$i -lt 16;$i++){
  if($cv -le 190054400){$on=$true}elseif($cv -ge 203161600){$on=$false}
  [long]$u=0;if($on){$u=327680000}
  [long]$nextP=($pv+327680000)/2;[long]$nextC=($cv+$u)/2
  $expected=@([string]($i+1),[string]$nextP,[string](327680000-$nextP),[string]$nextC,[string]($u-$nextC))
  if($on){$expected+= '5 V'}else{$expected+= '0 V'}
  $cells=$rows[$i].SelectNodes('x:th|x:td',$ns)
  if($cells.Count -ne 6){throw 'HOLD: cell count'}
  for($j=0;$j -lt 6;$j++){if($cells[$j].InnerText -cne $expected[$j]){throw 'HOLD: analytical table mismatch'}}
  $pv=$nextP;$cv=$nextC
 }
 $lines.Add('XHTML=XML_WELL_FORMED;16_ANALYTICAL_ROWS_MATCH;DTD_AND_BROWSER_NOT_TESTED')
 foreach($p in $paths){if((Get-FileHash -LiteralPath (Join-Path $root $p) -Algorithm SHA256).Hash -cne $hash[$p]){throw 'HOLD: source changed'};$lines.Add("$p SHA256="+$hash[$p])}
 $lines.Add('result=SCOPED_FIXTURES_PASS')
}catch{$lines.Add('result=HOLD');$lines.Add($_.Exception.Message);throw}
finally{[IO.File]::WriteAllLines((Join-Path $out 'biofizz-crown-r01-receipt.txt'),$lines)}
