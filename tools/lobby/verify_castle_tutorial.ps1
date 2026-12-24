param([string]$Executable='proj.win32/Debug.win32/cs.exe',[int[]]$Heights=@(850,1069,1280,1408),[string[]]$Modes=@('fresh','done','break','resume','recap'),[string]$OutputRoot='output/castle-tutorial')
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$keys=@('CS_CASTLE_REVIEW_PATH','CS_TUTORIAL_REVIEW','CS_BATTLE_MENU_REVIEW','CS_BATTLE_MENU_HEIGHT','CS_QA_ACCOUNT_PATH','CS_SOCIAL_REVIEW_URL','CS_QA_NET_POINTER_BOOT')
$saved=@{};foreach($key in $keys){$saved[$key]=[Environment]::GetEnvironmentVariable($key)}
$process=$null
try{
 foreach($height in $Heights){
  $review=Join-Path $root "$OutputRoot-$height"
  New-Item -ItemType Directory -Force $review|Out-Null
  $account=Join-Path $root ("output/rail-story/castle-tutorial-accounts/"+$height+"-"+[DateTime]::UtcNow.Ticks)
  New-Item -ItemType Directory -Force $account|Out-Null
  # Explicit consent fixture in an isolated local test account; this script
  # verifies the battle lesson, not the consent UI or a real user's consent.
  [IO.File]::WriteAllText((Join-Path $account 'terms.txt'),"#terms`t1`n#age_ok`t1`n#marketing`t0`n#marketing_night`t0`n")
  $env:CS_QA_ACCOUNT_PATH=$account.Replace('\','/')+'/'
  $env:CS_SOCIAL_REVIEW_URL=''
  $env:CS_QA_NET_POINTER_BOOT='1'
  $env:CS_CASTLE_REVIEW_PATH=$review.Replace('\','/')+'/'
  $env:CS_BATTLE_MENU_REVIEW='1';$env:CS_BATTLE_MENU_HEIGHT=[string]$height
  # fresh: new game to the end / done: completion, lobby hint, replay and skip
  # break: stop at the merge step / resume: relaunch and finish the same battle
  foreach($mode in $Modes){
   $env:CS_TUTORIAL_REVIEW=$mode
   Set-Content (Join-Path $review 'phases.log') ''
   $process=Start-Process (Join-Path $root $Executable) -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Hidden -PassThru
   $limit=[DateTime]::UtcNow.AddSeconds(600)
   do{
    Start-Sleep -Milliseconds 250
    $log=Get-Content (Join-Path $review 'phases.log') -Raw
    if($log -match 'FAIL'){throw $log}
    if($log -match 'PASS tutorial complete'){break}
    if($process.HasExited){throw "Review exited: $mode`n$log"}
   }while([DateTime]::UtcNow-lt $limit)
   if($log-notmatch 'PASS tutorial complete'){throw "Review timeout: $mode`n$log"}
   if($mode-eq 'fresh'){
    foreach($required in @('PASS preparation manually drags one gear card','PASS manual supply enables confirmation after gear drag','PASS preparation tutorial visibly focuses the actual confirm action with a readable caption','PASS tutorial confirms supply through Core input')){
     if(!$log.Contains($required)){throw "Missing $required in $mode`n$log"}
    }
   }
   if($mode-in @('fresh','resume','recap')){
    foreach($required in @('PASS first formation kill reaches its reward chest','PASS tutorial chest opens on actual touch','PASS first chest confirmation continues to cannon lesson','PASS tutorial cannon spends exactly one battle energy','PASS cannon kill reaches its reward chest','PASS cannon reward continues to companion roulette without leaving battle','PASS third enemy commits boss reward without region clear','PASS tutorial reward journal retains exact continuation and rewards')){
     if(!$log.Contains($required)){throw "Missing $required in $mode`n$log"}
    }
   }
   Copy-Item (Join-Path $review 'phases.log') (Join-Path $review "$mode.log")
   Stop-Process -Id $process.Id;$process=$null
   "PASS tutorial $mode at 640 x $height"
  }
 }
}finally{
 if($process-and !$process.HasExited){Stop-Process -Id $process.Id}
 foreach($key in $keys){[Environment]::SetEnvironmentVariable($key,$saved[$key])}
}
