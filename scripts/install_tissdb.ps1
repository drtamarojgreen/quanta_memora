# ==============================================================================
# Quanta Memora - Cross-Platform TissDB Installer (Windows PowerShell & Linux pwsh)
#
# Installs TissDB from https://github.com/drtamarojgreen/quanta_tissu (tissdb/)
# into third_party/tissdb, optionally builds Quanta Memora via CMake, loads
# SQL/templates.sql into data/tissdb, and runs unit + SORREL SDD tests.
#
# Usage:
#   powershell -ExecutionPolicy Bypass -File scripts/install_tissdb.ps1 -Build -LoadSql -WithTests
#   pwsh scripts/install_tissdb.ps1 -Build -LoadSql -WithTests
# ==============================================================================

[CmdletBinding()]
param(
    [string]$DestDir = "",
    [string]$RepoUrl = "https://github.com/drtamarojgreen/quanta_tissu.git",
    [string]$Ref = "",
    [string]$SourceDir = "",
    [string]$SqlFile = "",
    [string]$DataDir = "",
    [switch]$Force,
    [switch]$Build,
    [switch]$LoadSql,
    [switch]$WithTests,
    [switch]$Help
)

$ErrorActionPreference = "Stop"

function Join-Paths {
    param([string]$Base, [string[]]$Parts)
    $result = $Base
    foreach ($part in $Parts) {
        $result = Join-Path $result $part
    }
    return $result
}

function Test-IsWindowsPlatform {
    if ($env:OS -eq "Windows_NT") { return $true }
    if (Get-Variable -Name IsWindows -ErrorAction SilentlyContinue) {
        return [bool]$IsWindows
    }
    return $false
}

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
if ([string]::IsNullOrWhiteSpace($DestDir)) {
    $DestDir = Join-Paths $RepoRoot @("third_party", "tissdb")
}
if ([string]::IsNullOrWhiteSpace($SqlFile)) {
    $SqlFile = Join-Paths $RepoRoot @("SQL", "templates.sql")
}
if ([string]::IsNullOrWhiteSpace($DataDir)) {
    $DataDir = Join-Paths $RepoRoot @("data", "tissdb")
}

function Show-Usage {
    @"
Quanta Memora - TissDB Installer (Windows PowerShell & Linux/macOS pwsh)

Usage:
  powershell -ExecutionPolicy Bypass -File scripts/install_tissdb.ps1 [OPTIONS]
  pwsh scripts/install_tissdb.ps1 [OPTIONS]

Options:
  -DestDir DIR      Where to install TissDB sources (default: third_party/tissdb)
  -RepoUrl URL      Quanta Tissu git repository URL (default: $RepoUrl)
  -Ref REF          Optional git branch, tag, or commit SHA
  -SourceDir DIR    Copy tissdb from an existing local quanta_tissu or tissdb checkout
  -SqlFile FILE     SQL script to load into TissDB (default: SQL/templates.sql)
  -DataDir DIR      TissDB database directory (default: data/tissdb)
  -Force            Reinstall even if third_party/tissdb already exists
  -Build            Configure and build Quanta Memora with CMake after installing TissDB
  -LoadSql          Build memora_tissdb_loader (if needed) and load SqlFile into DataDir
  -WithTests        Run CTest (unit tests + SORREL SDD harness selftest + SDD scenarios)
  -Help             Show this help message
"@ | Write-Host
}

function Test-ValidTissDBDir {
    param([string]$Candidate)
    if ([string]::IsNullOrWhiteSpace($Candidate)) { return $false }
    return (Test-Path (Join-Paths $Candidate @("storage", "lsm_tree.h"))) -and
           (Test-Path (Join-Paths $Candidate @("query", "parser.h"))) -and
           (Test-Path (Join-Paths $Candidate @("query", "executor.h")))
}

if ($Help) {
    Show-Usage
    exit 0
}

Write-Host "====================================================" -ForegroundColor Blue
Write-Host "        Quanta Memora - TissDB Installer            " -ForegroundColor Blue
Write-Host "====================================================" -ForegroundColor Blue

if ((Test-ValidTissDBDir $DestDir) -and (-not $Force)) {
    Write-Host "[ok] TissDB is already installed at $DestDir (pass -Force to reinstall)" -ForegroundColor Green
} else {
    $parent = Split-Path -Parent $DestDir
    if (-not (Test-Path $parent)) {
        New-Item -ItemType Directory -Path $parent -Force | Out-Null
    }
    if (Test-Path $DestDir) {
        Remove-Item -Recurse -Force $DestDir
    }

    if (-not [string]::IsNullOrWhiteSpace($SourceDir)) {
        $resolvedSrc = (Resolve-Path $SourceDir).Path
        $tissdbSrc = $resolvedSrc
        if (Test-ValidTissDBDir (Join-Path $resolvedSrc "tissdb")) {
            $tissdbSrc = Join-Path $resolvedSrc "tissdb"
        }
        if (-not (Test-ValidTissDBDir $tissdbSrc)) {
            throw "SourceDir '$SourceDir' does not contain a valid TissDB directory."
        }
        Write-Host "[1/4] Copying TissDB from local source: $tissdbSrc" -ForegroundColor Yellow
        Copy-Item -Path $tissdbSrc -Destination $DestDir -Recurse -Force
        Write-Host "[ok] Installed TissDB to $DestDir" -ForegroundColor Green
    } else {
        if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
            throw "git is required to install TissDB from $RepoUrl."
        }
        $tmpDir = Join-Path ([System.IO.Path]::GetTempPath()) ("memora-tissdb-" + [System.Guid]::NewGuid().ToString("N"))
        New-Item -ItemType Directory -Path $tmpDir -Force | Out-Null
        try {
            Write-Host "[1/4] Fetching tissdb from $RepoUrl..." -ForegroundColor Yellow
            $cloneArgs = @("clone", "--depth", "1", "--filter=blob:none", "--sparse")
            if (-not [string]::IsNullOrWhiteSpace($Ref)) {
                $cloneArgs += @("--branch", $Ref)
            }
            $cloneArgs += @($RepoUrl, $tmpDir)
            & git @cloneArgs
            if ($LASTEXITCODE -ne 0) {
                if (Test-Path $tmpDir) { Remove-Item -Recurse -Force $tmpDir }
                $fallbackArgs = @("clone", "--depth", "1")
                if (-not [string]::IsNullOrWhiteSpace($Ref)) {
                    $fallbackArgs += @("--branch", $Ref)
                }
                $fallbackArgs += @($RepoUrl, $tmpDir)
                & git @fallbackArgs
                if ($LASTEXITCODE -ne 0) {
                    throw "Failed to clone $RepoUrl."
                }
            } else {
                & git -C $tmpDir sparse-checkout set tissdb
                if ($LASTEXITCODE -ne 0) {
                    throw "Failed to sparse-checkout tissdb from $RepoUrl."
                }
            }

            $tissdbSrc = Join-Path $tmpDir "tissdb"
            if (-not (Test-ValidTissDBDir $tissdbSrc)) {
                throw "Cloned repository did not contain expected TissDB sources under tissdb/."
            }
            Copy-Item -Path $tissdbSrc -Destination $DestDir -Recurse -Force
            Write-Host "[ok] Installed TissDB to $DestDir" -ForegroundColor Green
        } finally {
            if (Test-Path $tmpDir) {
                Remove-Item -Recurse -Force -ErrorAction SilentlyContinue $tmpDir
            }
        }
    }
}

$doBuildAll = $Build.IsPresent -or $WithTests.IsPresent
if ($doBuildAll -or $LoadSql.IsPresent) {
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
        throw "cmake is required to build Quanta Memora."
    }
    $buildDir = Join-Path $RepoRoot "build"
    Write-Host "[2/4] Configuring and building Quanta Memora via CMake..." -ForegroundColor Yellow
    $cmakeArgs = @("-S", $RepoRoot, "-B", $buildDir, "-DMEMORA_TISSDB_DIR=$DestDir")
    if ((Test-IsWindowsPlatform) -and
        (-not (Test-Path (Join-Path $buildDir "CMakeCache.txt"))) -and
        (-not (Get-Command cl -ErrorAction SilentlyContinue)) -and
        (Get-Command mingw32-make -ErrorAction SilentlyContinue)) {
        $cmakeArgs += @("-G", "MinGW Makefiles")
    }
    & cmake @cmakeArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed." }

    if ($doBuildAll) {
        & cmake --build $buildDir --parallel
        if ($LASTEXITCODE -ne 0) {
            & cmake --build $buildDir
            if ($LASTEXITCODE -ne 0) { throw "CMake build failed." }
        }
        Write-Host "[ok] Built all Quanta Memora targets in $buildDir" -ForegroundColor Green
    } else {
        & cmake --build $buildDir --target memora_tissdb_loader --parallel
        if ($LASTEXITCODE -ne 0) { throw "Failed to build memora_tissdb_loader." }
    }

    if ($LoadSql.IsPresent) {
        Write-Host "[3/4] Loading SQL template script into TissDB..." -ForegroundColor Yellow
        $loaderExe = ""
        foreach ($cand in @(
            (Join-Path $buildDir "memora_tissdb_loader.exe"),
            (Join-Path $buildDir "memora_tissdb_loader"),
            (Join-Paths $buildDir @("Release", "memora_tissdb_loader.exe")),
            (Join-Paths $buildDir @("Release", "memora_tissdb_loader")),
            (Join-Paths $buildDir @("Debug", "memora_tissdb_loader.exe")),
            (Join-Paths $buildDir @("Debug", "memora_tissdb_loader"))
        )) {
            if (Test-Path $cand) { $loaderExe = $cand; break }
        }
        if ([string]::IsNullOrWhiteSpace($loaderExe)) {
            throw "memora_tissdb_loader binary was not found in $buildDir."
        }
        & $loaderExe --sql $SqlFile --db-dir $DataDir --verify
        if ($LASTEXITCODE -ne 0) { throw "Failed to load $SqlFile into TissDB at $DataDir." }
        Write-Host "[ok] Loaded $SqlFile into TissDB ($DataDir)" -ForegroundColor Green
    }

    if ($WithTests.IsPresent) {
        Write-Host "[4/4] Running unit and SORREL SDD test suites..." -ForegroundColor Yellow
        & ctest --test-dir $buildDir --output-on-failure
        if ($LASTEXITCODE -ne 0) { throw "One or more CTest suites failed." }
        Write-Host "[ok] All test suites passed" -ForegroundColor Green
    }
}

Write-Host "`nTissDB setup complete." -ForegroundColor Green
