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
    $allowed = @('VS_DEV_SHELL', 'CMAKE', 'CMAKE_BIN', 'NINJA', 'NINJA_BIN',
        'CLANG_FORMAT', 'CPPCHECK', 'DUMP_ANALYZER')
    $values = @{}
    foreach ($line in Get-Content -LiteralPath $envPath) {
        if ($line.Trim().StartsWith('#')) { continue }
        $separator = $line.IndexOf('=')
        if ($separator -lt 1) { continue }
        $name = $line.Substring(0, $separator).Trim()
        if ($allowed -contains $name) { $values[$name] = $line.Substring($separator + 1).Trim() }
    }
    foreach ($name in @('VS_DEV_SHELL', 'CMAKE', 'NINJA')) {
        if (-not $values[$name] -or -not (Test-Path -LiteralPath $values[$name] -PathType Leaf)) {
            throw "$name is missing or invalid in Tools/tools.env. Run Tools/setup-tools-env.ps1 again."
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

function Get-BuildLayoutStatus {
    param([string]$BuildDirectory, [string]$ProjectRoot)
    $cachePath = Join-Path $BuildDirectory 'CMakeCache.txt'
    if (-not (Test-Path -LiteralPath $cachePath -PathType Leaf)) { return $false }
    $cache = Get-Content -LiteralPath $cachePath -Raw
    if ($cache -notmatch '(?m)^XRAY_SOURCE_LAYOUT:INTERNAL=Implement_Data_Docs\r?$') { return $false }
    $sourceMatch = [regex]::Match($cache, '(?m)^CMAKE_HOME_DIRECTORY:INTERNAL=([^\r\n]+)\r?$')
    if (-not $sourceMatch.Success) { return $false }
    $cachedRoot = [IO.Path]::GetFullPath($sourceMatch.Groups[1].Value).TrimEnd('\', '/')
    $currentRoot = [IO.Path]::GetFullPath($ProjectRoot).TrimEnd('\', '/')
    $sdkFolders = @{ RIGEL_ROOT = 'Rigel'; NEUROR_ROOT = 'NeuroR' }
    foreach ($sdkName in $sdkFolders.Keys) {
        $sdkMatch = [regex]::Match($cache, "(?m)^${sdkName}:PATH=([^\r\n]+)\r?$")
        if (-not $sdkMatch.Success) { return $false }
        $cachedSdkRoot = [IO.Path]::GetFullPath($sdkMatch.Groups[1].Value).TrimEnd('\', '/')
        $bundledSdkRoot = [IO.Path]::GetFullPath(
            (Join-Path $ProjectRoot "Third_Party/$($sdkFolders[$sdkName])")).TrimEnd('\', '/')
        if ($cachedSdkRoot -ieq $bundledSdkRoot -and $cachedSdkRoot -cne $bundledSdkRoot) { return $false }
    }
    return $cachedRoot -ieq $currentRoot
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
        $objects['CMakeFiles/xray_pipeline.dir/Implement/common/Pipeline.cpp.obj'] = 'Pipeline.h'
    }
    if ($App -in @('All', 'Method1')) { $objects['CMakeFiles/method1.dir/Implement/method_1/Main.cpp.obj'] = 'Pipeline.h' }
    if ($App -in @('All', 'Method2')) { $objects['CMakeFiles/method2.dir/Implement/method_2/Main.cpp.obj'] = 'Pipeline.h' }
    if ($App -in @('All', 'Method3')) { $objects['CMakeFiles/method3.dir/Implement/method_3/Main.cpp.obj'] = 'LearningMethodLauncher.h' }
    if ($App -in @('All', 'Method4')) { $objects['CMakeFiles/method4.dir/Implement/method_4/Main.cpp.obj'] = 'LearningMethodLauncher.h' }
    if ($App -in @('All', 'VolumeGeneration')) {
        $objects['CMakeFiles/xray_volume_generation.dir/Implement/volume_generation/Config.cpp.obj'] = 'VolumeGeneration.h'
        $objects['CMakeFiles/volume_generation.dir/Implement/volume_generation/Main.cpp.obj'] = 'VolumeGeneration.h'
    }
    if ($App -in @('All', 'DataGeneration')) {
        $objects['CMakeFiles/xray_generation.dir/Implement/data_generation/Volume.cpp.obj'] = 'DataGeneration.h'
        $objects['CMakeFiles/data_generation.dir/Implement/data_generation/Main.cpp.obj'] = 'DataGeneration.h'
        $objects['CMakeFiles/xray_generation.dir/Implement/data_generation/Config.cpp.obj'] = 'DataGeneration.h'
    }
    if ($App -in @('All', 'AnalysisVisualization')) {
        $objects['CMakeFiles/xray_analysis.dir/Implement/analysis_visualization/Analysis.cpp.obj'] = 'Analysis.h'
        $objects['CMakeFiles/analysis_visualization.dir/Implement/analysis_visualization/Main.cpp.obj'] = 'Analysis.h'
    }
    if ($App -in @('All', 'Preprocessing')) {
        $objects['CMakeFiles/xray_preprocessing.dir/Implement/preprocessing/Preprocessing.cpp.obj'] = 'Preprocessing.h'
        $objects['CMakeFiles/preprocessing.dir/Implement/preprocessing/Main.cpp.obj'] = 'Preprocessing.h'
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
    $roots = @('Implement/common', 'Implement/volume_generation', 'Implement/data_generation', 'Implement/preprocessing',
        'Implement/method_1', 'Implement/method_2', 'Implement/method_3', 'Implement/method_4', 'Implement/analysis_visualization')
    foreach ($root in $roots) {
        $sourceRoot = Join-Path $ProjectRoot $root
        if (Test-Path -LiteralPath $sourceRoot -PathType Container) {
            Get-ChildItem -LiteralPath $sourceRoot -Recurse -File |
                Where-Object { $_.Extension -in @('.h', '.hpp', '.cpp', '.cc', '.cxx') } |
                ForEach-Object { $_.FullName }
        }
    }
}
