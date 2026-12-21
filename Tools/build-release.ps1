param(
    [ValidateSet('All', 'VolumeGeneration', 'DataGeneration', 'Preprocessing', 'Method1', 'Method2', 'Method3', 'Method4', 'AnalysisVisualization')]
    [string]$App = 'All',
    [switch]$Configure
)
& (Join-Path $PSScriptRoot 'build.ps1') -Configuration Release -App $App -Configure:$Configure
