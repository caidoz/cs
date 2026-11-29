param(
 [ValidateSet('hero','buff','combined')][string]$Mode='combined',
 [ValidateRange(850,1600)][int]$Height=1408,
 [switch]$Build
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$exe=Join-Path $root 'proj.win32/Debug.win32/cs_battle_feel.exe'
if($Build -or !(Test-Path -LiteralPath $exe)){
 $msbuild='C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe'
 & $msbuild (Join-Path $root 'proj.win32/cs.vcxproj') '/t:Build' '/p:Configuration=Debug' '/p:Platform=Win32' '/p:PreviewTargetName=cs_battle_feel' '/p:PreviewIntDir=Debug.castle-entry-scroll\' '/m:4' '/v:minimal' '/nologo'
 if($LASTEXITCODE -ne 0){throw 'Skill sample build failed.'}
}
$storage=Join-Path $root ('output/crew-skill-sample/manual-'+$Mode)
New-Item -ItemType Directory -Force -Path $storage | Out-Null
# The native review path isolates writable game data and suppresses normal saves.
$flags=@{CS_MERGE_REVIEW='1';CS_MERGE_REVIEW_HEIGHT="$Height";CS_MERGE_REVIEW_PATH=($storage.Replace('\','/')+'/');CS_CREW_SKILL_SAMPLE=$Mode}
$previous=@{}
foreach($key in $flags.Keys){$previous[$key]=[Environment]::GetEnvironmentVariable($key,'Process');[Environment]::SetEnvironmentVariable($key,$flags[$key],'Process')}
try{
 $process=Start-Process -FilePath $exe -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Normal -PassThru
 Write-Host "NPC skill sample: $Mode (PID $($process.Id)). Use Attack; the top buttons change fixtures or reset."
 Write-Host "Isolated sample storage: $storage"
}finally{foreach($key in $flags.Keys){[Environment]::SetEnvironmentVariable($key,$previous[$key],'Process')}}
