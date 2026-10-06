param(
    [ValidateSet('All', 'DataGeneration', 'Method1', 'Method2')]
    [string]$App = 'All',
    [switch]$Configure,
    [switch]$Test
)
& (Join-Path $PSScriptRoot 'build.ps1') -Configuration Release -App $App -Configure:$Configure -Test:$Test
