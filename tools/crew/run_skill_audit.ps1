param(
 [ValidateRange(0,2)][int]$Hero=0,
 [ValidateRange(0,200)][int]$Case=0,
 [ValidateRange(850,1600)][int]$Height=1408
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$exe=Join-Path $root 'proj.win32/Debug.win32/cs.exe'
if(!(Test-Path -LiteralPath $exe)){throw 'Build Debug / Win32 first.'}
$folder=Join-Path $root ('output/manual-skill-audit/h'+$Hero+'-case'+$Case+'-'+(Get-Date -Format yyyyMMdd-HHmmss))
$account=Join-Path $folder 'account'
New-Item -ItemType Directory -Path $account -Force | Out-Null
$flags=@{CS_MERGE_REVIEW='1';CS_MERGE_REVIEW_HEIGHT="$Height";CS_MERGE_REVIEW_PATH=($folder.Replace('\','/')+'/');CS_CREW_SKILL_MATRIX='1';CS_CREW_SKILL_MATRIX_HERO="$Hero";CS_SKILL_FULL_AUDIT='1';CS_SKILL_AUDIT_CASE="$Case";CS_SKILL_PRESENTATION_AUDIT='1';CS_SKILL_STRENGTH_AUDIT='1';CS_SFX_TRACE='1';CS_CONTACT_SHARE_REVIEW='1';CS_DEBUG_LOCAL_SAVE='1';CS_QA_ACCOUNT_PATH=($account.Replace('\','/')+'/');CS_SOCIAL_REVIEW_URL=''}
$previous=@{}
foreach($key in $flags.Keys){$previous[$key]=[Environment]::GetEnvironmentVariable($key,'Process');[Environment]::SetEnvironmentVariable($key,$flags[$key],'Process')}
try{
 $proc=Start-Process -FilePath $exe -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Normal -PassThru
 Write-Host "Native skill replay PID $($proc.Id). Attach Visual Studio to this process for breakpoints."
 Write-Host "Isolated fixture and captures: $folder"
 Write-Host 'cases.tsv lists every skill and its single/duplicate case index. The replay stops after this case.'
}finally{foreach($key in $flags.Keys){[Environment]::SetEnvironmentVariable($key,$previous[$key],'Process')}}
