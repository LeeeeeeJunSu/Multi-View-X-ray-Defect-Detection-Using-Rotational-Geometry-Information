$ErrorActionPreference = 'Stop'
$script:ToolsScriptRoot = $PSScriptRoot

function Add-ToolPathEntry {
    param([string]$PathEntry)
    if ($PathEntry -and (Test-Path -LiteralPath $PathEntry -PathType Container)) {
        if (@($env:Path -split ';') -notcontains $PathEntry) { $env:Path = "$PathEntry;$env:Path" }
    }
}

function Import-ToolsEnv {
    $envPath = Join-Path $script:ToolsScriptRoot 'tools.env'
    if (-not (Test-Path -LiteralPath $envPath -PathType Leaf)) {
        & (Join-Path $script:ToolsScriptRoot 'setup-tools-env.ps1')
    }
    $allowed = @('VS_DEV_SHELL', 'CMAKE', 'CMAKE_BIN', 'CTEST', 'NINJA', 'NINJA_BIN',
        'CLANG_FORMAT', 'CPPCHECK', 'DUMP_ANALYZER')
    $values = @{}
    foreach ($line in Get-Content -LiteralPath $envPath) {
        if ($line.Trim().StartsWith('#')) { continue }
        $separator = $line.IndexOf('=')
        if ($separator -lt 1) { continue }
        $name = $line.Substring(0, $separator).Trim()
        if ($allowed -contains $name) { $values[$name] = $line.Substring($separator + 1).Trim() }
    }
    foreach ($name in @('VS_DEV_SHELL', 'CMAKE', 'CTEST', 'NINJA')) {
        if (-not $values[$name] -or -not (Test-Path -LiteralPath $values[$name] -PathType Leaf)) {
            throw "$name is missing or invalid in tools/tools.env. Run tools/setup-tools-env.ps1 again."
        }
    }
    foreach ($name in $allowed) { [Environment]::SetEnvironmentVariable($name, $values[$name], 'Process') }
    Add-ToolPathEntry $env:CMAKE_BIN
    Add-ToolPathEntry $env:NINJA_BIN
}

function Initialize-MsvcBuildEnvironment {
    $env:VSLANG = '1033'
    & $env:VS_DEV_SHELL -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
    $env:VSLANG = '1033'
    if (-not (Get-Command cl.exe -CommandType Application -ErrorAction SilentlyContinue) -or
        $env:VSCMD_ARG_TGT_ARCH -ne 'x64') {
        throw 'The Visual Studio developer shell did not initialize the x64 C++ toolchain.'
    }
}

function Assert-NinjaMsvcDependencies {
    param([string]$BuildDirectory, [string]$App)
    $rulesPath = Join-Path $BuildDirectory 'CMakeFiles/rules.ninja'
    if (-not (Test-Path -LiteralPath $rulesPath) -or
        (Get-Content -LiteralPath $rulesPath -Raw) -notmatch
            '(?m)^msvc_deps_prefix = Note: including file: *\r?$') {
        throw 'Ninja requires English MSVC include output. Reconfigure with -Configure (VSLANG=1033).'
    }
    $objects = @{}
    if ($App -in @('All', 'Method1', 'Method2')) {
        $objects['CMakeFiles/xray_pipeline.dir/common/Pipeline.cpp.obj'] = 'Pipeline.h'
    }
    if ($App -in @('All', 'Method1')) { $objects['CMakeFiles/method1.dir/02_method_1/Main.cpp.obj'] = 'Pipeline.h' }
    if ($App -in @('All', 'Method2')) { $objects['CMakeFiles/method2.dir/03_method_2/Main.cpp.obj'] = 'Pipeline.h' }
    if ($App -in @('All', 'DataGeneration')) {
        $objects['CMakeFiles/xray_generation.dir/01_data_generation/Volume.cpp.obj'] = 'DataGeneration.h'
        $objects['CMakeFiles/data_generation.dir/01_data_generation/Main.cpp.obj'] = 'DataGeneration.h'
        $objects['CMakeFiles/xray_generation.dir/01_data_generation/Config.cpp.obj'] = 'Settings.h'
    }
    foreach ($objectPath in $objects.Keys) {
        $expectedHeader = $objects[$objectPath]
        $output = @(& $env:NINJA -C $BuildDirectory -t deps $objectPath 2>&1)
        if ($LASTEXITCODE -ne 0 -or ($output -join "`n") -notmatch '#deps\s+[1-9][0-9]*' -or
            ($output -join "`n") -notmatch [regex]::Escape($expectedHeader)) {
            throw "Ninja did not track $expectedHeader for $objectPath. Reconfigure with -Configure."
        }
    }
}

function Get-ProjectCppFiles {
    param([string]$ProjectRoot)
    $roots = @('common', '00_volume_generation', '01_data_generation', '02_method_1', '03_method_2',
        '04_method_3', '05_method_4', '06_analysis_visualization', 'tests')
    foreach ($root in $roots) {
        $sourceRoot = Join-Path $ProjectRoot $root
        if (Test-Path -LiteralPath $sourceRoot -PathType Container) {
            Get-ChildItem -LiteralPath $sourceRoot -Recurse -File |
                Where-Object { $_.Extension -in @('.h', '.hpp', '.cpp', '.cc', '.cxx') } |
                ForEach-Object { $_.FullName }
        }
    }
}
