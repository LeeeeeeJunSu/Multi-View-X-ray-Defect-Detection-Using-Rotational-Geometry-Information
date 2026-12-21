param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [ValidateSet('VolumeGeneration', 'DataGeneration', 'Preprocessing', 'Method1', 'Method2', 'Method3', 'Method4', 'AnalysisVisualization')]
    [string]$App = 'Method1',
    [string]$ConfigPath = '',
    [switch]$ValidateOnly,
    [switch]$PrepareOnly,
    [switch]$ShowHelp,
    [switch]$SkipBuild
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'import-tools-env.ps1')
$projectRoot = Split-Path $PSScriptRoot -Parent
Import-ToolsEnv
if ($PrepareOnly -and ($App -ne 'DataGeneration' -or $ValidateOnly)) {
    throw '-PrepareOnly requires -App DataGeneration and cannot be combined with -ValidateOnly.'
}
if (-not $SkipBuild) {
    & (Join-Path $PSScriptRoot 'build.ps1') -Configuration $Configuration -App $App
}
$runtimeDirectory = Join-Path $projectRoot "Build/$Configuration"
if ($SkipBuild -and -not (Get-BuildLayoutStatus -BuildDirectory $runtimeDirectory -ProjectRoot $projectRoot)) {
    throw "Build files use a different source layout. Run Tools/build-$($Configuration.ToLowerInvariant()).ps1 before -SkipBuild."
}
$executableName = @{ VolumeGeneration = 'volume_generation.exe'; DataGeneration = 'data_generation.exe'; Preprocessing = 'preprocessing.exe'; Method1 = 'method1.exe'; Method2 = 'method2.exe'; Method3 = 'method3.exe'; Method4 = 'method4.exe'; AnalysisVisualization = 'analysis_visualization.exe' }[$App]
$executable = Join-Path $runtimeDirectory $executableName
if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) {
    throw "Executable missing: $executable. Run Tools/build-$($Configuration.ToLowerInvariant()).ps1."
}
if ($ShowHelp) {
    $arguments = @('--help')
} else {
    # Ordinary runs pass no arguments; configs live in Data/input/<stage>/config.json.
    $arguments = @()
    if ($ConfigPath) {
        if (-not [IO.Path]::IsPathRooted($ConfigPath)) {
            $ConfigPath = Join-Path $projectRoot $ConfigPath
        }
        if (-not (Test-Path -LiteralPath $ConfigPath -PathType Leaf)) {
            throw "Config missing: $ConfigPath."
        }
        $arguments += (Resolve-Path -LiteralPath $ConfigPath).Path
    }
    if ($ValidateOnly) { $arguments += '--validate' }
    if ($PrepareOnly) { $arguments += '--prepare' }
}
Add-ToolPathEntry $runtimeDirectory
$projectName = @{ VolumeGeneration = 'volume_generation'; DataGeneration = 'data_generation'; Preprocessing = 'preprocessing'; Method1 = 'method_1'; Method2 = 'method_2'; Method3 = 'method_3'; Method4 = 'method_4'; AnalysisVisualization = 'analysis_visualization' }[$App]
Push-Location (Join-Path $projectRoot "Data/input/$projectName")
try {
    & $executable @arguments
    if ($LASTEXITCODE -ne 0) { throw "$App exited with code $LASTEXITCODE." }
} finally {
    Pop-Location
}
