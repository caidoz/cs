param([string]$Executable='proj.win32/Debug.win32/cs.exe',[int[]]$Heights=@(850,1069,1280,1408),[string[]]$Modes=@('fresh','done','break','resume','recap'))
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$keys=@('CS_CASTLE_REVIEW_PATH','CS_TUTORIAL_REVIEW','CS_BATTLE_MENU_REVIEW','CS_BATTLE_MENU_HEIGHT')
$saved=@{};foreach($key in $keys){$saved[$key]=[Environment]::GetEnvironmentVariable($key)}
$process=$null
try{
 foreach($height in $Heights){
  $review=Join-Path $root "output/castle-tutorial-$height"
  New-Item -ItemType Directory -Force $review|Out-Null
  $fixtureSave=Join-Path $review 'serverdb.dat'
  if(Test-Path -LiteralPath $fixtureSave){Remove-Item -LiteralPath $fixtureSave}
  $env:CS_CASTLE_REVIEW_PATH=$review.Replace('\','/')+'/'
  $env:CS_BATTLE_MENU_REVIEW='1';$env:CS_BATTLE_MENU_HEIGHT=[string]$height
  # fresh: new game to the end / done: completion, lobby hint, replay and skip
  # break: stop at the merge step / resume: relaunch and finish the same battle
  foreach($mode in $Modes){
   $env:CS_TUTORIAL_REVIEW=$mode
   Set-Content (Join-Path $review 'phases.log') ''
   $process=Start-Process (Join-Path $root $Executable) -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Hidden -PassThru
   $limit=[DateTime]::UtcNow.AddSeconds(240)
   do{
    Start-Sleep -Milliseconds 250
    $log=Get-Content (Join-Path $review 'phases.log') -Raw
    if($log -match 'FAIL'){throw $log}
    if($log -match 'PASS tutorial complete'){break}
    if($process.HasExited){throw "Review exited: $mode`n$log"}
   }while([DateTime]::UtcNow-lt $limit)
   if($log-notmatch 'PASS tutorial complete'){throw "Review timeout: $mode`n$log"}
   if($mode-in @('fresh','resume','recap')){
    foreach($required in @('PASS first monster kill ends at the reward chest','PASS tutorial chest opens on actual touch','PASS reward confirmation completes tutorial and returns to lobby','PASS first reward presentation is saved for resume without another grant')){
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
