$ErrorActionPreference='Stop'
$root=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$source=Join-Path $root 'asset_library/work/steam-libuv-1.23.1'
$revision='d2282b3d67821dc53c907c2155fa8c5c6ce25180'
if(!(Test-Path -LiteralPath $source)){
    & git clone --depth 1 --branch v1.23.1 https://github.com/libuv/libuv.git $source
    if($LASTEXITCODE){throw 'Could not fetch the pinned official libuv source'}
}
$actual=& git -C $source rev-parse HEAD
if($actual -ne $revision){throw 'Unexpected libuv source revision'}
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$installation=& $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -property installationPath
$cmake=Join-Path $installation 'Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe'
if(!(Test-Path -LiteralPath $cmake)){throw 'Install the Visual Studio C++ CMake tools component'}
$build=Join-Path $root 'output/steam/libuv-build'
& $cmake -S $source -B $build -G 'Visual Studio 17 2022' -A Win32
if($LASTEXITCODE){throw 'libuv configuration failed'}
& $cmake --build $build --config Release --target uv
if($LASTEXITCODE){throw 'libuv release build failed'}
$dest=Join-Path $root 'proj.steam/runtime/win32'
New-Item -ItemType Directory -Path $dest -Force | Out-Null
Copy-Item -LiteralPath (Join-Path $build 'Release/uv.dll') -Destination (Join-Path $dest 'uv.dll') -Force
Copy-Item -LiteralPath (Join-Path $source 'LICENSE') -Destination (Join-Path $dest 'LICENSE-libuv.txt') -Force
Write-Output 'Built the pinned x86 libuv release DLL without debug CRT dependencies.'
