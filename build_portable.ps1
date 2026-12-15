param([string]$Compiler = $env:CXX)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    if (-not $Compiler) {
        $bundled = Join-Path $PSScriptRoot '..\..\work\llvm-mingw-20260602-ucrt-x86_64\bin\clang++.exe'
        if (Test-Path -LiteralPath $bundled) { $Compiler = (Resolve-Path -LiteralPath $bundled).Path }
        elseif (Get-Command g++ -ErrorAction SilentlyContinue) { $Compiler = (Get-Command g++).Source }
        else { throw 'Set CXX or pass -Compiler with a C++17 compiler path.' }
    }
    New-Item -ItemType Directory -Force bin | Out-Null
    $sources = Get-ChildItem graphics,game -Filter '*.cpp' | ForEach-Object FullName
    & $Compiler -std=c++17 -O2 -Wall -Wextra -Wpedantic tests/test_algorithms.cpp $sources -static -o bin/test_algorithms.exe
    if ($LASTEXITCODE -ne 0) { throw 'Algorithm test build failed.' }
    & ./bin/test_algorithms.exe
    if ($LASTEXITCODE -ne 0) { throw 'Algorithm tests failed.' }
    & $Compiler -std=c++17 -O2 -Wall -Wextra -Wpedantic -DFREEGLUT_STATIC '-Ivendor/freeglut/include' main.cpp $sources vendor/freeglut/lib/libfreeglut_static.a -lopengl32 -lwinmm -lgdi32 -static -o bin/SpaceOdyssey3D.exe
    if ($LASTEXITCODE -ne 0) { throw 'Game build failed.' }
    Write-Output 'Build and tests complete. Run bin/SpaceOdyssey3D.exe.'
} finally { Pop-Location }
