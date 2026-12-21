param(
    [ValidateSet('VolumeGeneration', 'DataGeneration', 'Preprocessing', 'Method1', 'Method2', 'Method3', 'Method4', 'AnalysisVisualization')]
    [string]$App = 'Method1',
    [string]$ConfigPath = '',
    [switch]$ValidateOnly,
    [switch]$PrepareOnly,
    [switch]$ShowHelp,
    [switch]$SkipBuild
)
& (Join-Path $PSScriptRoot 'run.ps1') -Configuration Release -App $App -ConfigPath $ConfigPath -ValidateOnly:$ValidateOnly -PrepareOnly:$PrepareOnly -ShowHelp:$ShowHelp -SkipBuild:$SkipBuild
