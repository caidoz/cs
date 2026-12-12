param([string]$PreviewName='cs_rail_narrow.exe',[string]$StatusFile='rail-narrow-publish.txt')
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$source=Join-Path $root ('proj.win32/Debug.win32/'+$PreviewName)
$target=Join-Path $root 'proj.win32/Debug.win32/cs.exe'
$log=Join-Path $root ('output/'+$StatusFile)
$original=(Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash
$expected=(Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash
"Waiting for the running game to close; verified preview SHA256: $expected"|Set-Content -LiteralPath $log
for($attempt=0;$attempt -lt 1440;$attempt++){
 $running=@(Get-Process -Name cs -ErrorAction SilentlyContinue | Where-Object {$_.Path -eq $target})
 if($running.Count -eq 0){
  if((Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash -ne $original){'Skipped: default binary changed after publication was queued.'|Set-Content -LiteralPath $log;exit 0}
  if((Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash -ne $expected){'Skipped: preview binary changed after publication was queued.'|Set-Content -LiteralPath $log;exit 0}
  try{Copy-Item -LiteralPath $source -Destination $target -Force
   if((Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash -ne $expected){throw 'Published binary hash mismatch'}
   "Published verified $PreviewName binary: $expected"|Set-Content -LiteralPath $log;exit 0
  }catch{if($attempt -ge 1439){throw}}
 }
 Start-Sleep -Seconds 5
}
'Pending: game remained open; verified preview is available.'|Set-Content -LiteralPath $log
