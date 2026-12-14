# Builds and runs the Quanta Memora SORREL SDD test suite (Windows PowerShell & Linux/macOS pwsh).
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

$RepoRoot = (Resolve-Path (Join-Paths $PSScriptRoot @("..", ".."))).Path
Push-Location $RepoRoot
try {
    $BuildDir = Join-Path $RepoRoot "build"
    $cmakeArgs = @("-S", $RepoRoot, "-B", $BuildDir)
    if ((Test-IsWindowsPlatform) -and
        (-not (Test-Path (Join-Path $BuildDir "CMakeCache.txt"))) -and
        (-not (Get-Command cl -ErrorAction SilentlyContinue)) -and
        (Get-Command mingw32-make -ErrorAction SilentlyContinue)) {
        $cmakeArgs += @("-G", "MinGW Makefiles")
    }
    & cmake @cmakeArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake configure failed." }

    & cmake --build $BuildDir --target memora_sdd_tests --parallel
    if ($LASTEXITCODE -ne 0) {
        & cmake --build $BuildDir --target memora_sdd_tests
        if ($LASTEXITCODE -ne 0) { throw "Failed to build memora_sdd_tests." }
    }

    $Runner = ""
    foreach ($cand in @(
        (Join-Path $BuildDir "memora_sdd_tests.exe"),
        (Join-Path $BuildDir "memora_sdd_tests"),
        (Join-Paths $BuildDir @("Release", "memora_sdd_tests.exe")),
        (Join-Paths $BuildDir @("Release", "memora_sdd_tests")),
        (Join-Paths $BuildDir @("Debug", "memora_sdd_tests.exe")),
        (Join-Paths $BuildDir @("Debug", "memora_sdd_tests"))
    )) {
        if (Test-Path $cand) { $Runner = $cand; break }
    }
    if ([string]::IsNullOrWhiteSpace($Runner)) {
        throw "memora_sdd_tests binary not found in $BuildDir."
    }

    $SelftestScript = Join-Paths $RepoRoot @("tests", "sdd", "selftest", "run_selftest.ps1")
    & $SelftestScript -Runner $Runner
    if ($LASTEXITCODE -ne 0) { throw "SDD harness self-test failed." }

    $TissdbFacts = Join-Paths $RepoRoot @("tests", "sdd", "facts", "tissdb.facts")
    $TemplatesFacts = Join-Paths $RepoRoot @("tests", "sdd", "facts", "templates.facts")
    & $Runner $TissdbFacts $TemplatesFacts
    if ($LASTEXITCODE -ne 0) { throw "SDD scenarios failed." }

    Write-Host "MEMORA SDD SUITE PASSED" -ForegroundColor Green
} finally {
    Pop-Location
}
