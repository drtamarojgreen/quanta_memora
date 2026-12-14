# Proves the SORREL SDD harness can fail: each broken facts file must be reported as what it is.
# If a check here fails, the suite's passes mean nothing.
# Usage: powershell -ExecutionPolicy Bypass -File tests/sdd/selftest/run_selftest.ps1 <sdd_runner.exe>

param(
    [Parameter(Mandatory = $true)]
    [string]$Runner
)

$ErrorActionPreference = "Continue"
$RunnerPath = (Resolve-Path $Runner).Path
$WorkDir = Join-Path ([System.IO.Path]::GetTempPath()) ("quanta_sdd_selftest_" + [System.Guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Path $WorkDir -Force | Out-Null
$PrevLocation = Get-Location
Set-Location $WorkDir

$script:Failures = 0

function Write-Scenario {
    param([string]$FileName, [string]$CardName, [string]$ExtraLines)
    $content = "Scenario: under test`nSpec: self-test`nCard: $CardName`n$ExtraLines`n"
    [System.IO.File]::WriteAllText((Join-Path $WorkDir $FileName), $content, (New-Object System.Text.UTF8Encoding($false)))
}

function Write-RawFile {
    param([string]$FileName, [string]$Content)
    [System.IO.File]::WriteAllText((Join-Path $WorkDir $FileName), $Content, (New-Object System.Text.UTF8Encoding($false)))
}

function Invoke-Check {
    param(
        [string]$What,
        [int]$ExpectedExit,
        [string]$ExpectedText,
        [string[]]$RunnerArgs
    )
    $out = (& $RunnerPath @RunnerArgs 2>&1 | Out-String)
    $status = $LASTEXITCODE
    if (($status -ne $ExpectedExit) -or (-not $out.Contains($ExpectedText))) {
        Write-Host "not ok - ${What}: exit $status, expected $ExpectedExit and [$ExpectedText], got:"
        $out -split "`r?`n" | ForEach-Object { Write-Host "    $_" }
        $script:Failures++
    } else {
        Write-Host "ok - $What"
    }
}

try {
    Write-Scenario "right.facts" "selftest_reports" "Is Input = x`nExpect Value = x"
    Invoke-Check "a true expectation passes" 0 "1 passed, 0 failed" @("right.facts")

    Write-Scenario "wrong.facts" "selftest_reports" "Is Input = x`nExpect Value = y"
    Invoke-Check "a false expectation fails" 1 "expected [y], got [x]" @("wrong.facts")

    Write-Scenario "abort.facts" "selftest_crash" "Expect Value = reached"
    Invoke-Check "an abort fails even after passing checks" 1 "CRASHED" @("abort.facts")

    Write-Scenario "segv.facts" "selftest_segfault" "Expect Value = reached"
    Invoke-Check "a segfault fails, and the run continues" 1 "CRASHED" @("segv.facts", "right.facts")
    Invoke-Check "the run continues past a crash" 1 "1 passed, 1 failed" @("segv.facts", "right.facts")

    Write-Scenario "hang.facts" "selftest_hang" "Timeout: 1`nExpect Value = reached"
    Invoke-Check "a hang fails" 1 "HUNG" @("hang.facts")

    Write-Scenario "throw.facts" "selftest_throw" "Expect Value = reached"
    Invoke-Check "an exception fails" 1 "threw an exception: deliberate" @("throw.facts")

    Write-Scenario "exit.facts" "selftest_exit" "Expect Value = reached"
    Invoke-Check "exiting early fails, even with status 0" 1 "stopped early" @("exit.facts")

    Write-Scenario "unused.facts" "selftest_reports" "Is Input = x`nIs Ignored = z`nExpect Value = x"
    Invoke-Check "a fact the card never reads fails" 1 "fact never used: Ignored" @("unused.facts")

    Write-Scenario "unevaluated.facts" "selftest_reports" "Is Input = x`nExpect Value = x`nExpect Other = y"
    Invoke-Check "an expectation never evaluated fails" 1 "expectation never evaluated: Other" @("unevaluated.facts")

    Write-Scenario "nothing.facts" "selftest_nothing" "Expect Value = x"
    Invoke-Check "a card that does nothing fails" 1 "expectation never evaluated: Value" @("nothing.facts")

    Write-Scenario "missing_fact.facts" "selftest_reports" "Expect Value ="
    Invoke-Check "asking for an absent fact fails" 1 "does not give: Input" @("missing_fact.facts")

    Write-Scenario "stray.facts" "selftest_stray_file" "Is Marker = a`nExpect Value = yes`nExpect Isolated = a"
    Write-Scenario "stray2.facts" "selftest_stray_file" "Is Marker = b`nExpect Value = yes`nExpect Isolated = b"
    Invoke-Check "scenarios do not share a directory" 0 "2 passed, 0 failed" @("stray.facts", "stray2.facts")
    if (-not (Test-Path (Join-Path $WorkDir "left_behind.txt"))) {
        Write-Host "ok - nothing is left where the suite was run"
    } else {
        Write-Host "not ok - files left behind"
        $script:Failures++
    }

    Invoke-Check "a missing facts file cannot pass" 2 "could not open" @("no_such.facts")
    Write-RawFile "empty.facts" ""
    Invoke-Check "an empty facts file cannot pass" 2 "no scenarios" @("empty.facts")
    Write-RawFile "typo.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`nExpct Value = x`n"
    Invoke-Check "a misspelt line cannot be ignored" 2 "not understood" @("typo.facts")
    Write-RawFile "card.facts" "Scenario: x`nSpec: s`nCard: no_such_card`nExpect Value = x`n"
    Invoke-Check "an unknown card cannot pass" 2 "no card named" @("card.facts")
    Write-RawFile "none.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`n"
    Invoke-Check "a scenario that expects nothing cannot pass" 2 "expects nothing" @("none.facts")
    Write-RawFile "nospec.facts" "Scenario: x`nCard: selftest_reports`nIs Input = x`nExpect Value = x`n"
    Invoke-Check "a scenario with no source cannot pass" 2 "cites no spec" @("nospec.facts")
    Write-RawFile "repeat.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`nExpect Value = x`nExpect Value = y`n"
    Invoke-Check "a repeated key cannot hide one" 2 "repeated key" @("repeat.facts")
    Write-RawFile "bad_bypass.facts" "selftest_reports =`n"
    Invoke-Check "an invalid bypass entry cannot pass" 2 "Invalid bypass" @("--bypass", "bad_bypass.facts", "right.facts")
    Invoke-Check "no arguments cannot pass" 2 "Usage" @()

    if ($script:Failures -ne 0) {
        Write-Error "The SDD harness is not trustworthy: $script:Failures self-test check(s) failed."
        exit 1
    }
    Write-Host "The SDD harness can fail: all self-test checks behaved."
    exit 0
} finally {
    Set-Location $PrevLocation
    if (Test-Path $WorkDir) {
        Remove-Item -Recurse -Force -ErrorAction SilentlyContinue $WorkDir
    }
}
