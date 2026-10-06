$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'import-tools-env.ps1')
Import-ToolsEnv
if (-not $env:CLANG_FORMAT -or -not (Test-Path -LiteralPath $env:CLANG_FORMAT -PathType Leaf)) {
    throw 'clang-format is unavailable. Install LLVM and run Tools/setup-tools-env.ps1.'
}
$projectRoot = Split-Path $PSScriptRoot -Parent
$files = @(Get-ProjectCppFiles -ProjectRoot $projectRoot)
for ($index = 0; $index -lt $files.Count; $index += 50) {
    $last = [Math]::Min($index + 49, $files.Count - 1)
    & $env:CLANG_FORMAT --style=file --dry-run --Werror $files[$index..$last]
    if ($LASTEXITCODE -ne 0) { throw 'C++ format check failed.' }
}
Write-Output "Format check passed ($($files.Count) files)."
