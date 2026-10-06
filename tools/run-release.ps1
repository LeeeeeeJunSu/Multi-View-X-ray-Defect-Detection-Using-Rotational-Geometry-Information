param(
    [ValidateSet('Method1', 'Method2')]
    [string]$App = 'Method1',
    [string]$ConfigPath = '',
    [switch]$ValidateOnly,
    [switch]$ShowHelp,
    [switch]$SkipBuild
)
& (Join-Path $PSScriptRoot 'run.ps1') -Configuration Release -App $App -ConfigPath $ConfigPath -ValidateOnly:$ValidateOnly -ShowHelp:$ShowHelp -SkipBuild:$SkipBuild
