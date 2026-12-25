Param(
    [Parameter(Mandatory=$false)]
    [String] $qmodName = "BurnMarks",
    [Parameter(Mandatory=$false)]
    [Switch] $help
)

$ErrorActionPreference = "Stop"
if ($help) {
    Write-Output "Builds BurnMarks.qmod from mod.template.json and build/libBurnMarks.so."
    exit 0
}

& "$PSScriptRoot/validate-modjson.ps1"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$manifest = Get-Content "./mod.json" -Raw | ConvertFrom-Json
$files = @("./mod.json")
foreach ($entry in @($manifest.modFiles) + @($manifest.libraryFiles) + @($manifest.lateModFiles)) {
    if ([string]::IsNullOrWhiteSpace($entry)) { continue }
    $candidate = "./build/$entry"
    if (-not (Test-Path $candidate)) { $candidate = "./extern/libs/$entry" }
    if (-not (Test-Path $candidate)) { throw "Required QMOD file not found: $entry" }
    $files += $candidate
}
if ($manifest.coverImage -and (Test-Path "./$($manifest.coverImage)")) {
    $files += "./$($manifest.coverImage)"
}

$zip = "$qmodName.zip"
$qmod = "$qmodName.qmod"
if (Test-Path $zip) { Remove-Item $zip -Force }
if (Test-Path $qmod) { Remove-Item $qmod -Force }
Compress-Archive -Path $files -DestinationPath $zip -CompressionLevel Optimal
Move-Item $zip $qmod -Force
Write-Output "Created $qmod"
