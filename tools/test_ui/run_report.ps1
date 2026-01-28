param(
    [string]$BuildDir = "",
    [string]$OutDir = "reports",
    [switch]$Open,
    [string]$RunName = ""
)

$repoRoot = Resolve-Path -LiteralPath (Join-Path $PSScriptRoot "..\\..")

function Find-TestExe([string]$root) {
    $candidates = @(
        "tests\\Debug\\ca_tests.exe",
        "Debug\\ca_tests.exe",
        "tests\\Release\\ca_tests.exe",
        "Release\\ca_tests.exe"
    )
    foreach ($candidate in $candidates) {
        $path = Join-Path $root $candidate
        if (Test-Path -LiteralPath $path) {
            return $path
        }
    }
    return $null
}

$testExe = $null
if ($BuildDir) {
    $buildPath = Resolve-Path -LiteralPath $BuildDir -ErrorAction Stop
    $testExe = Find-TestExe $buildPath
} else {
    $knownBuilds = @(
        "build\\vs2019-debug",
        "build\\vs2022-debug",
        "build\\debug",
        "build\\vs2019-release",
        "build\\vs2022-release",
        "build\\release"
    )
    foreach ($build in $knownBuilds) {
        $candidateRoot = Join-Path $repoRoot $build
        if (Test-Path -LiteralPath $candidateRoot) {
            $testExe = Find-TestExe $candidateRoot
            if ($testExe) {
                $BuildDir = $candidateRoot
                break
            }
        }
    }
}

if (-not $testExe) {
    Write-Error "ca_tests.exe not found. Build the tests target or pass -BuildDir."
    exit 1
}

$outPath = Join-Path $repoRoot $OutDir
if (-not (Test-Path -LiteralPath $outPath)) {
    New-Item -ItemType Directory -Force -Path $outPath | Out-Null
}

$junitPath = Join-Path $outPath "test-results.xml"
& $testExe -r junit -o $junitPath
$exitCode = $LASTEXITCODE

if (-not $RunName) {
    $RunName = Split-Path -Leaf $BuildDir
}

$reportPath = Join-Path $outPath "test-report.html"
$historyPath = Join-Path $outPath "history.json"
$generator = Join-Path $PSScriptRoot "generate_report.ps1"
& $generator -JUnit $junitPath -Out $reportPath -History $historyPath -RunName $RunName

if ($Open) {
    Start-Process $reportPath
}

if ($exitCode -ne 0) {
    Write-Warning "Tests reported failures. Report generated at $reportPath"
}

exit $exitCode
