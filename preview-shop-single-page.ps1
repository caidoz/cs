param([switch]$Tall)
$ErrorActionPreference='Stop'
$root=$PSScriptRoot
$exe=Join-Path $root 'proj.win32/Debug.win32/cs-shop-single-after-20261222.frozen.exe'
if(!(Test-Path -LiteralPath $exe)){throw 'The validated shop build is missing.'}
$storage=Join-Path $root 'output/shop-single-page-20261222/manual'
New-Item -ItemType Directory -Force -Path (Join-Path $storage 'account') | Out-Null
$previous=@{}
foreach($entry in [Environment]::GetEnvironmentVariables('Process').GetEnumerator()){
 if($entry.Key.StartsWith('CS_')){$previous[$entry.Key]=$entry.Value;[Environment]::SetEnvironmentVariable($entry.Key,$null,'Process')}
}
$flags=@{CS_SHOP_SINGLE_REVIEW='1';CS_BATTLE_MENU_REVIEW='1';CS_BATTLE_MENU_HEIGHT=$(if($Tall){'1408'}else{'850'});CS_CASTLE_REVIEW_PATH=($storage.Replace('\','/')+'/');CS_DEBUG_LOCAL_SAVE='1';CS_QA_ACCOUNT_PATH=((Join-Path $storage 'account').Replace('\','/')+'/');CS_SOCIAL_REVIEW_URL='';CS_HIDE_DEBUG='1'}
try{
 foreach($key in $flags.Keys){[Environment]::SetEnvironmentVariable($key,$flags[$key],'Process')}
 # Explicit interactive review window; all writable state stays in this fixture.
 $process=Start-Process -FilePath $exe -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Normal -PassThru
 Write-Host "Single shop detail / 30-day monthly list. PID $($process.Id)."
 $process.Id | Set-Content -LiteralPath (Join-Path $storage 'process-id.txt')
}finally{
 foreach($key in $flags.Keys){[Environment]::SetEnvironmentVariable($key,$null,'Process')}
 foreach($key in $previous.Keys){[Environment]::SetEnvironmentVariable($key,$previous[$key],'Process')}
}
