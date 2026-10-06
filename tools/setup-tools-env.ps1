$ErrorActionPreference = 'Stop'

function Find-FirstPath {
    param([string[]]$Candidates)
    foreach ($candidate in $Candidates) {
        if (-not $candidate) { continue }
        foreach ($resolved in @(Resolve-Path -Path $candidate -ErrorAction SilentlyContinue)) {
            if (Test-Path -LiteralPath $resolved.Path -PathType Leaf) { return $resolved.Path }
        }
    }
    return $null
}

function Find-Tool {
    param([string]$Name, [string]$Override, [string[]]$Candidates)
    if ($Override) {
        if (Test-Path -LiteralPath $Override -PathType Leaf) { return (Resolve-Path -LiteralPath $Override).Path }
        Write-Warning "$Name override does not exist; searching installed tools: $Override"
    }
    $found = Find-FirstPath -Candidates $Candidates
    if ($found) { return $found }
    $command = Get-Command $Name -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($command) { return $command.Source }
    return $null
}

$programFilesX86 = [Environment]::GetEnvironmentVariable('ProgramFiles(x86)')
$vsDevShell = Find-Tool -Name 'Launch-VsDevShell.ps1' -Override $env:VS_DEV_SHELL -Candidates @()
if (-not $vsDevShell) {
    $vsWhere = Find-FirstPath -Candidates @(
        "$programFilesX86/Microsoft Visual Studio/Installer/vswhere.exe",
        "$env:ProgramFiles/Microsoft Visual Studio/Installer/vswhere.exe"
    )
    if ($vsWhere) {
        $vsArguments = @('-latest', '-products', '*', '-requires',
            'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath')
        $installation = & $vsWhere @vsArguments -version '[17.0,18.0)' | Select-Object -First 1
        if (-not $installation) { $installation = & $vsWhere @vsArguments | Select-Object -First 1 }
        if ($installation) {
            $vsDevShell = Find-FirstPath -Candidates @("$installation/Common7/Tools/Launch-VsDevShell.ps1")
        }
    }
}
if (-not $vsDevShell) {
    $vsDevShell = Find-FirstPath -Candidates @(
        "$env:ProgramFiles/Microsoft Visual Studio/2022/*/Common7/Tools/Launch-VsDevShell.ps1",
        "$programFilesX86/Microsoft Visual Studio/2022/*/Common7/Tools/Launch-VsDevShell.ps1"
    )
}
$vsRoot = ''
if ($vsDevShell) {
    $vsRoot = Split-Path (Split-Path (Split-Path $vsDevShell -Parent) -Parent) -Parent
}
$qtToolRoots = @('C:/Qt/Tools', 'D:/Qt/Tools', 'E:/Qt/Tools')
$cmake = Find-Tool -Name 'cmake.exe' -Override $env:CMAKE -Candidates @(
    foreach ($root in $qtToolRoots) { "$root/CMake*/bin/cmake.exe" }
    "$env:ProgramFiles/CMake/bin/cmake.exe"
    "$programFilesX86/CMake/bin/cmake.exe"
    "$vsRoot/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe"
    "$env:LOCALAPPDATA/Programs/CMake/bin/cmake.exe"
    "$env:USERPROFILE/scoop/apps/cmake/current/bin/cmake.exe"
)
$ninja = Find-Tool -Name 'ninja.exe' -Override $env:NINJA -Candidates @(
    foreach ($root in $qtToolRoots) { "$root/Ninja*/ninja.exe" }
    "$vsRoot/Common7/IDE/CommonExtensions/Microsoft/CMake/Ninja/ninja.exe"
    "$env:ProgramFiles/Ninja/ninja.exe"
    "$env:LOCALAPPDATA/Programs/Ninja/ninja.exe"
    "$env:USERPROFILE/scoop/apps/ninja/current/ninja.exe"
)
$clangFormat = Find-Tool -Name 'clang-format.exe' -Override $env:CLANG_FORMAT -Candidates @(
    "$env:ProgramFiles/LLVM/bin/clang-format.exe"
    "$programFilesX86/LLVM/bin/clang-format.exe"
    "$vsRoot/VC/Tools/Llvm/x64/bin/clang-format.exe"
    "$vsRoot/VC/Tools/Llvm/bin/clang-format.exe"
    "$env:LOCALAPPDATA/Programs/LLVM/bin/clang-format.exe"
    "$env:USERPROFILE/scoop/apps/llvm/current/bin/clang-format.exe"
)
$cppcheck = Find-Tool -Name 'cppcheck.exe' -Override $env:CPPCHECK -Candidates @(
    "$env:ProgramFiles/Cppcheck/cppcheck.exe"
    "$programFilesX86/Cppcheck/cppcheck.exe"
    "$env:LOCALAPPDATA/Programs/Cppcheck/cppcheck.exe"
    "$env:USERPROFILE/scoop/apps/cppcheck/current/cppcheck.exe"
)
$dumpAnalyzer = Find-Tool -Name 'cdb.exe' -Override $env:DUMP_ANALYZER -Candidates @(
    "$programFilesX86/Windows Kits/*/Debuggers/x64/cdb.exe"
    "$env:ProgramFiles/Windows Kits/*/Debuggers/x64/cdb.exe"
)
$ctest = $null
if ($cmake) { $ctest = Find-FirstPath -Candidates @((Join-Path (Split-Path $cmake -Parent) 'ctest.exe')) }

$required = [ordered]@{
    VS_DEV_SHELL = $vsDevShell
    CMAKE = $cmake
    CTEST = $ctest
    NINJA = $ninja
}
$missing = @($required.Keys | Where-Object { -not $required[$_] })
if ($missing.Count -gt 0) {
    throw ("Required tools were not found: " + ($missing -join ', ') +
        '. Install Visual Studio C++ x64 tools, a Windows SDK, CMake 3.24+, and Ninja.')
}
$versionOutput = @(& $cmake --version)
$versionText = $versionOutput | Select-Object -First 1
if ($LASTEXITCODE -ne 0 -or $versionText -notmatch '(\d+\.\d+\.\d+)') {
    throw "Cannot read CMake version: $cmake"
}
if ([version]$Matches[1] -lt [version]'3.24.0') { throw "CMake 3.24+ is required: $versionText" }
$ninjaVersion = & $ninja --version
if ($LASTEXITCODE -ne 0) { throw "Cannot run Ninja: $ninja" }

$tools = [ordered]@{
    VS_DEV_SHELL = $vsDevShell
    CMAKE = $cmake
    CMAKE_BIN = (Split-Path $cmake -Parent)
    CTEST = $ctest
    NINJA = $ninja
    NINJA_BIN = (Split-Path $ninja -Parent)
    CLANG_FORMAT = $clangFormat
    CPPCHECK = $cppcheck
    DUMP_ANALYZER = $dumpAnalyzer
}
$lines = @('# Local development tool paths. Generated by tools/setup-tools-env.ps1.')
foreach ($name in $tools.Keys) { $lines += "$name=$($tools[$name])" }
$envPath = Join-Path $PSScriptRoot 'tools.env'
[IO.File]::WriteAllLines($envPath, $lines, (New-Object Text.UTF8Encoding($false)))
Write-Output "Created $envPath"
Write-Output "$versionText; Ninja $ninjaVersion"
foreach ($name in $tools.Keys) {
    if ($tools[$name]) { Write-Output "$name=$($tools[$name])" }
    else { Write-Output "$name unavailable (optional; required only by its tool script)" }
}
