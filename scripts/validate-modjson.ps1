$ErrorActionPreference = "Stop"
$manifest = "./mod.json"
$template = "./mod.template.json"

if (-not (Test-Path $template)) { throw "mod.template.json is missing." }
$needsUpdate = -not (Test-Path $manifest)
if (-not $needsUpdate) {
    $needsUpdate = (Get-Item $template).LastWriteTimeUtc -gt (Get-Item $manifest).LastWriteTimeUtc
}
if ($needsUpdate) {
    & qpm qmod manifest
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
$json = Get-Content $manifest -Raw
try { $null = $json | ConvertFrom-Json } catch { throw "Generated mod.json is invalid JSON: $_" }
Write-Output "Generated and validated mod.json JSON syntax."
