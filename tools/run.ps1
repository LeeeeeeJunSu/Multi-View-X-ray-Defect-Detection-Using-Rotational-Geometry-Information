param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [ValidateSet('DataGeneration', 'Method1', 'Method2')]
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
$executableName = @{ DataGeneration = 'data_generation.exe'; Method1 = 'method1.exe'; Method2 = 'method2.exe' }[$App]
$executable = Join-Path $runtimeDirectory $executableName
if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) {
    throw "Executable missing: $executable. Run tools/build-$($Configuration.ToLowerInvariant()).ps1."
}
if ($ShowHelp) {
    $arguments = @('--help')
} else {
    # Ordinary runs pass no arguments; configs live in input/<project>/config.json.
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
$projectName = @{ DataGeneration = '01_data_generation'; Method1 = '02_method_1'; Method2 = '03_method_2' }[$App]
Push-Location (Join-Path $projectRoot "input/$projectName")
try {
    & $executable @arguments
    if ($LASTEXITCODE -ne 0) { throw "$App exited with code $LASTEXITCODE." }
} finally {
    Pop-Location
}
