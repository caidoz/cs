param([switch]$Package, [string]$BuildRoot='')
$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
if(!$BuildRoot){$BuildRoot=Join-Path $root 'output/steam/build/win32'}
$BuildRoot=[IO.Path]::GetFullPath($BuildRoot)
if(!$BuildRoot.StartsWith($root+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){throw 'Steam build output must stay inside this workspace'}
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
if(!(Test-Path -LiteralPath $vswhere)){throw 'Visual Studio Build Tools with Desktop C++ are required'}
$msbuild=& $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if(!$msbuild){throw 'MSBuild was not found'}
$project=Join-Path $root 'proj.win32/cs.vcxproj'
& $msbuild $project /m /nologo /v:minimal /p:Configuration=Release /p:Platform=Win32 /p:BuildProjectReferences=false /p:SteamPcBuild=true "/p:SteamBuildRoot=$BuildRoot" "/p:SolutionDir=$(Join-Path $root 'proj.win32')\"
if($LASTEXITCODE){throw "Steam PC build failed: $LASTEXITCODE"}
if($Package){
    & python (Join-Path $PSScriptRoot 'package.py') --build-dir (Join-Path $BuildRoot 'bin')
    if($LASTEXITCODE){throw 'Steam package validation failed'}
}
