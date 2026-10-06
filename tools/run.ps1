param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [ValidateSet('Method1', 'Method2')]
    [string]$App = 'Method1',
    [string]$ConfigPath = '',
    [switch]$ValidateOnly,
    [switch]$ShowHelp,
    [switch]$SkipBuild
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'import-tools-env.ps1')
$projectRoot = Split-Path $PSScriptRoot -Parent
Import-ToolsEnv
if (-not $SkipBuild) {
    & (Join-Path $PSScriptRoot 'build.ps1') -Configuration $Configuration -App $App
}
$runtimeDirectory = Join-Path $projectRoot "Build/$Configuration"
$executable = Join-Path $runtimeDirectory ($App.ToLowerInvariant() + '.exe')
if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) {
    throw "Executable missing: $executable. Run tools/build-$($Configuration.ToLowerInvariant()).ps1."
}
if ($ShowHelp) {
    $arguments = @('--help')
} else {
    if (-not $ConfigPath) {
        $methodDirectory = @{ Method1 = '02_method_1'; Method2 = '03_method_2' }[$App]
        $ConfigPath = Join-Path $projectRoot "$methodDirectory/config.json"
    } elseif (-not [IO.Path]::IsPathRooted($ConfigPath)) {
        $ConfigPath = Join-Path $projectRoot $ConfigPath
    }
    if (-not (Test-Path -LiteralPath $ConfigPath -PathType Leaf)) {
        throw "Config missing: $ConfigPath. Copy config.example.json to config.json and set your model/images/geometry."
    }
    $arguments = @((Resolve-Path -LiteralPath $ConfigPath).Path)
    if ($ValidateOnly) { $arguments += '--validate' }
}
Add-ToolPathEntry $runtimeDirectory
Push-Location $projectRoot
try {
    & $executable @arguments
    if ($LASTEXITCODE -ne 0) { throw "$App exited with code $LASTEXITCODE." }
} finally {
    Pop-Location
}
