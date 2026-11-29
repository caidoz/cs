param(
 [ValidateSet('Defense','Turn')][string]$Mode='Turn',
 [ValidateRange(850,1600)][int]$Height=1408,
 [switch]$Build
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$exe=Join-Path $root 'proj.win32/Debug.win32/cs_game_modes.exe'
if($Build -or !(Test-Path -LiteralPath $exe)){
 & 'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe' (Join-Path $root 'proj.win32/cs.vcxproj') '/t:Build' '/p:Configuration=Debug' '/p:Platform=Win32' '/p:PreviewTargetName=cs_game_modes' '/p:PreviewIntDir=Debug.castle-entry-scroll\' '/m:4' '/v:minimal' '/nologo'
 if($LASTEXITCODE -ne 0){throw 'Defense build failed.'}
}
$storage=Join-Path $root ('output/realtime-defense/manual-'+$Mode)
New-Item -ItemType Directory -Force -Path $storage | Out-Null
$flags=@{CS_MERGE_REVIEW='1';CS_MERGE_REVIEW_HEIGHT="$Height";CS_MERGE_REVIEW_PATH=($storage.Replace('\','/')+'/');CS_DEFENSE_SAMPLE='1';CS_TURN_MODE=$(if($Mode -eq 'Turn'){'1'}else{$null})}
$previous=@{}
foreach($key in $flags.Keys){$previous[$key]=[Environment]::GetEnvironmentVariable($key,'Process');[Environment]::SetEnvironmentVariable($key,$flags[$key],'Process')}
try{
 $process=Start-Process -FilePath $exe -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Normal -PassThru
 Write-Host "$Mode preview (PID $($process.Id)). Isolated storage: $storage"
}finally{foreach($key in $flags.Keys){[Environment]::SetEnvironmentVariable($key,$previous[$key],'Process')}}
