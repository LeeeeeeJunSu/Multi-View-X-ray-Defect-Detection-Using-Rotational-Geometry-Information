param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'import-tools-env.ps1')
Import-ToolsEnv
if (-not $env:CPPCHECK -or -not (Test-Path -LiteralPath $env:CPPCHECK -PathType Leaf)) {
    throw 'cppcheck is unavailable. Install cppcheck and run Tools/setup-tools-env.ps1.'
}
$projectRoot = Split-Path $PSScriptRoot -Parent
$databasePath = Join-Path $projectRoot "Build/$Configuration/compile_commands.json"
if (-not (Test-Path -LiteralPath $databasePath)) {
    throw "Compile database missing: $databasePath. Run Tools/build-$($Configuration.ToLowerInvariant()).ps1."
}
if (-not (Get-BuildLayoutStatus -BuildDirectory (Split-Path $databasePath -Parent) -ProjectRoot $projectRoot)) {
    throw "Compile database uses a different source layout. Run Tools/build-$($Configuration.ToLowerInvariant()).ps1."
}
$sources = @(Get-ProjectCppFiles -ProjectRoot $projectRoot)
$compileDatabase = Get-Content -LiteralPath $databasePath -Raw | ConvertFrom-Json
$database = @($compileDatabase | Where-Object {
    $sourcePath = $_.file
    if (-not [IO.Path]::IsPathRooted($sourcePath)) { $sourcePath = Join-Path $_.directory $sourcePath }
    $sources -contains [IO.Path]::GetFullPath($sourcePath)
})
if ($database.Count -eq 0) { throw 'No project sources in the compile database.' }
$analysisDirectory = Join-Path $projectRoot 'Build/cppcheck'
New-Item -ItemType Directory -Path $analysisDirectory -Force | Out-Null
$filteredPath = Join-Path $analysisDirectory "compile_commands_$Configuration.json"
[IO.File]::WriteAllText($filteredPath, (ConvertTo-Json -InputObject $database -Depth 8),
    (New-Object Text.UTF8Encoding($false)))
$arguments = @("--project=$filteredPath", '--enable=warning,performance,portability',
    '--std=c++17', '--platform=win64', '--inline-suppr', '--suppress=missingIncludeSystem',
    '--suppress=*:*/Third_Party/*', '--suppress=*:Third_Party/*', '--error-exitcode=1')
Push-Location $projectRoot
try {
    & $env:CPPCHECK @arguments
    if ($LASTEXITCODE -ne 0) { throw 'C++ static analysis failed.' }
} finally {
    Pop-Location
}
