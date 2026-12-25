param(
  [switch]$clean
)

$ErrorActionPreference = "Stop"

if ($clean -and (Test-Path "./build")) {
  Remove-Item "./build" -Recurse -Force
}

cmake -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -B build
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build ./build
exit $LASTEXITCODE