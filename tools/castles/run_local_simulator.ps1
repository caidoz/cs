param(
    [string]$AccountPath = 'output/rail-story/gear-reset-20261219-850/manual-fresh-20261219-180448'
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$account = [IO.Path]::GetFullPath((Join-Path $root $AccountPath))
$outputRoot = [IO.Path]::GetFullPath((Join-Path $root 'output')) + [IO.Path]::DirectorySeparatorChar
if (!$account.StartsWith($outputRoot, [StringComparison]::OrdinalIgnoreCase)) {
    throw 'Local simulator accounts must stay inside the workspace output directory.'
}
$exe = Join-Path $root 'proj.win32/Debug.win32/cs.exe'
if (!(Test-Path -LiteralPath $exe)) { throw "Build the Debug simulator first: $exe" }
if (!(Test-Path -LiteralPath $account)) { New-Item -ItemType Directory -Path $account | Out-Null }
$values = @{
    CS_DEBUG_LOCAL_SAVE = '1'
    CS_SOCIAL_REVIEW_URL = ''
    CS_QA_ACCOUNT_PATH = $account.Replace('\', '/') + '/'
    CS_BATTLE_MENU_REVIEW = '1'
    CS_BATTLE_MENU_HEIGHT = '850'
}
$oldValues = @{}
try {
    foreach ($key in $values.Keys) {
        $oldValues[$key] = [Environment]::GetEnvironmentVariable($key, 'Process')
        [Environment]::SetEnvironmentVariable($key, $values[$key], 'Process')
    }
    $game = Start-Process -FilePath $exe -WorkingDirectory (Join-Path $root 'Resources') -WindowStyle Normal -PassThru
    Write-Output "Local simulator PID=$($game.Id); account=$account"
} finally {
    foreach ($key in $oldValues.Keys) { [Environment]::SetEnvironmentVariable($key, $oldValues[$key], 'Process') }
}
