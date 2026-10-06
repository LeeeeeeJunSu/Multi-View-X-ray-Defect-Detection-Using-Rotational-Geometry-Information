param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Release',
    [string]$BuildDirectory = '',
    [ValidateSet('All', 'DataGeneration', 'Method1', 'Method2')]
    [string]$App = 'All',
    [switch]$Configure,
    [switch]$Test
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'import-tools-env.ps1')
$projectRoot = Split-Path $PSScriptRoot -Parent
Import-ToolsEnv
Initialize-MsvcBuildEnvironment
if ([string]::IsNullOrWhiteSpace($BuildDirectory)) {
    $BuildDirectory = Join-Path $projectRoot "Build/$Configuration"
} elseif (-not [IO.Path]::IsPathRooted($BuildDirectory)) {
    $BuildDirectory = Join-Path $projectRoot $BuildDirectory
}
$cachePath = Join-Path $BuildDirectory 'CMakeCache.txt'
Push-Location $projectRoot
try {
    if ($Configure -or -not (Test-Path -LiteralPath $cachePath)) {
        $arguments = @('-S', $projectRoot, '-B', $BuildDirectory, '-G', 'Ninja',
            '-DCMAKE_CXX_COMPILER=cl.exe', "-DCMAKE_MAKE_PROGRAM=$env:NINJA",
            "-DCMAKE_BUILD_TYPE=$Configuration", '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON', '-DBUILD_TESTING=ON')
        if ($Configure) { $arguments = @('--fresh') + $arguments }
        & $env:CMAKE @arguments
        if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed.' }
    } else {
        $cache = Get-Content -LiteralPath $cachePath -Raw
        if ($cache -notmatch '(?m)^CMAKE_GENERATOR:INTERNAL=Ninja\r?$' -or
            $cache -notmatch "(?m)^CMAKE_BUILD_TYPE:STRING=$Configuration\r?$") {
            throw 'The build cache uses a different generator/configuration. Run with -Configure.'
        }
    }
    $arguments = @('--build', $BuildDirectory, '--parallel')
    $target = @{ DataGeneration = 'data_generation'; Method1 = 'method1'; Method2 = 'method2' }[$App]
    if ($App -ne 'All') { $arguments += @('--target', $target) }
    if ($Test -and $App -ne 'All') {
        $arguments += @('pipeline_tests', 'data_generation_tests')
    }
    & $env:CMAKE @arguments
    if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
    Assert-NinjaMsvcDependencies -BuildDirectory $BuildDirectory -App $App
    if ($Test) {
        & $env:CTEST --test-dir $BuildDirectory --output-on-failure
        if ($LASTEXITCODE -ne 0) { throw 'Project tests failed.' }
    }
} finally {
    Pop-Location
}
