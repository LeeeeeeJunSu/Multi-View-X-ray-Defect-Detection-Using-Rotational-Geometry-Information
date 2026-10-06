param(
    [ValidateSet('All', 'DataGeneration', 'Method1', 'Method2')]
    [string]$App = 'All',
    [switch]$Configure,
    [switch]$Test
)
& (Join-Path $PSScriptRoot 'build.ps1') -Configuration Debug -App $App -Configure:$Configure -Test:$Test
