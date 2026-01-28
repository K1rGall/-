param(
    [Parameter(Mandatory = $true)]
    [string]$JUnit,
    [Parameter(Mandatory = $true)]
    [string]$Out,
    [string]$History = "",
    [string]$RunName = ""
)

$junitPath = Resolve-Path -LiteralPath $JUnit -ErrorAction Stop
$outDir = Split-Path -Parent $Out
if ($outDir -and -not (Test-Path -LiteralPath $outDir)) {
    New-Item -ItemType Directory -Force -Path $outDir | Out-Null
}

[xml]$xml = Get-Content -LiteralPath $junitPath -Raw
$suites = @()
if ($xml.testsuites -and $xml.testsuites.testsuite) {
    $suites = @($xml.testsuites.testsuite)
} elseif ($xml.testsuite) {
    $suites = @($xml.testsuite)
}

$tests = @()
foreach ($suite in $suites) {
    foreach ($case in @($suite.testcase)) {
        $status = "passed"
        $message = ""
        $details = ""
        if ($case.failure) {
            $status = "failed"
            $failure = @($case.failure)[0]
            $message = $failure.message
            $details = $failure.'#text'
        } elseif ($case.error) {
            $status = "error"
            $error = @($case.error)[0]
            $message = $error.message
            $details = $error.'#text'
        } elseif ($case.skipped) {
            $status = "skipped"
        }

        $time = 0.0
        if ($case.time) {
            [double]$time = $case.time
        }

        $tests += [pscustomobject]@{
            name = $case.name
            classname = $case.classname
            time = $time
            status = $status
            message = $message
            details = ($details -replace "`r`n?", "`n").Trim()
        }
    }
}

$total = $tests.Count
$failures = @($tests | Where-Object { $_.status -eq "failed" }).Count
$errors = @($tests | Where-Object { $_.status -eq "error" }).Count
$skipped = @($tests | Where-Object { $_.status -eq "skipped" }).Count
$passed = $total - $failures - $errors - $skipped

$duration = 0.0
foreach ($suite in $suites) {
    if ($suite.time) {
        $duration += [double]$suite.time
    }
}
if ($duration -eq 0 -and $tests.Count -gt 0) {
    $duration = ($tests | Measure-Object -Property time -Sum).Sum
}

$suiteNames = ($suites | ForEach-Object { $_.name } | Where-Object { $_ }) -join ", "
$meta = [pscustomobject]@{
    generatedAt = (Get-Date).ToUniversalTime().ToString("yyyy-MM-ddTHH:mm:ssZ")
    runName = $RunName
    suiteName = $suiteNames
    source = $junitPath.Path
}

$historyItems = @()
if ($History) {
    $historyDir = Split-Path -Parent $History
    if ($historyDir -and -not (Test-Path -LiteralPath $historyDir)) {
        New-Item -ItemType Directory -Force -Path $historyDir | Out-Null
    }
    if (Test-Path -LiteralPath $History) {
        try {
            $historyItems = @(Get-Content -LiteralPath $History -Raw | ConvertFrom-Json)
        } catch {
            $historyItems = @()
        }
    }
    $historyItems = @($historyItems)
    $passRate = 0
    if ($total -gt 0) {
        $passRate = [math]::Round(($passed / $total) * 100, 2)
    }
    $historyItems += [pscustomobject]@{
        generatedAt = $meta.generatedAt
        runName = $meta.runName
        total = $total
        passed = $passed
        failed = $failures
        errors = $errors
        skipped = $skipped
        time = [math]::Round($duration, 6)
        passRate = $passRate
    }
    $historyItems = @($historyItems | Select-Object -Last 30)
    $historyItems | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath $History -Encoding UTF8
}

$report = [pscustomobject]@{
    meta = $meta
    summary = [pscustomobject]@{
        tests = $total
        passed = $passed
        failures = $failures
        errors = $errors
        skipped = $skipped
        time = [math]::Round($duration, 6)
    }
    tests = $tests
    history = $historyItems
}

$templatePath = Join-Path $PSScriptRoot "report_template.html"
$template = Get-Content -LiteralPath $templatePath -Raw
$json = $report | ConvertTo-Json -Depth 6
$json = $json -replace "</script>", "<\/script>"
$html = $template -replace "__REPORT_DATA__", $json
$html | Set-Content -LiteralPath $Out -Encoding UTF8

Write-Host "Report written to $Out"
