param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Release',
    [string]$BuildDirectory = '',
    [ValidateSet('All', 'VolumeGeneration', 'DataGeneration', 'Preprocessing', 'Method1', 'Method2', 'Method3', 'Method4', 'AnalysisVisualization')]
    [string]$App = 'All',
    [switch]$Configure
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
    $freshConfigure = $Configure
    if (-not $Configure -and (Test-Path -LiteralPath $cachePath -PathType Leaf)) {
        $cache = Get-Content -LiteralPath $cachePath -Raw
        if ($cache -notmatch '(?m)^CMAKE_GENERATOR:INTERNAL=Ninja\r?$' -or
            $cache -notmatch "(?m)^CMAKE_BUILD_TYPE:STRING=$Configuration\r?$") {
            throw 'The build cache uses a different generator/configuration. Run with -Configure.'
        }
        $freshConfigure = -not (Get-BuildLayoutStatus -BuildDirectory $BuildDirectory -ProjectRoot $projectRoot)
    }
    if ($freshConfigure -or -not (Test-Path -LiteralPath $cachePath -PathType Leaf)) {
        $arguments = @('-S', $projectRoot, '-B', $BuildDirectory, '-G', 'Ninja',
            '-DCMAKE_CXX_COMPILER=cl.exe', "-DCMAKE_MAKE_PROGRAM=$env:NINJA",
            "-DCMAKE_BUILD_TYPE=$Configuration", '-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        if ($freshConfigure) { $arguments = @('--fresh') + $arguments }
        & $env:CMAKE @arguments
        if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed.' }
    }
    $arguments = @('--build', $BuildDirectory, '--parallel')
    $target = @{ VolumeGeneration = 'volume_generation'; DataGeneration = 'data_generation'; Preprocessing = 'preprocessing'; Method1 = 'method1'; Method2 = 'method2'; Method3 = 'method3'; Method4 = 'method4'; AnalysisVisualization = 'analysis_visualization' }[$App]
    if ($App -ne 'All') { $arguments += @('--target', $target) }
    & $env:CMAKE @arguments
    if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
    Assert-NinjaMsvcDependencies -BuildDirectory $BuildDirectory -App $App
} finally {
    Pop-Location
}
