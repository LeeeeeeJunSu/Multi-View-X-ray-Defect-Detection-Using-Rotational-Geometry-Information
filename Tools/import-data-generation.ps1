param(
    [string]$SourceDirectory = 'D:/output',
    [string]$DestinationRoot = 'Data/output/data_generation'
)
$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path $PSScriptRoot -Parent
if (-not [IO.Path]::IsPathRooted($SourceDirectory)) { $SourceDirectory = Join-Path $projectRoot $SourceDirectory }
if (-not [IO.Path]::IsPathRooted($DestinationRoot)) { $DestinationRoot = Join-Path $projectRoot $DestinationRoot }
& python (Join-Path $PSScriptRoot 'import_data_generation.py') $SourceDirectory $DestinationRoot
if ($LASTEXITCODE -ne 0) { throw 'Capture import failed. The source and existing runs were preserved.' }

