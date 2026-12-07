param(
    [string]$ArduinoCli = 'arduino-cli',
    [string]$Config, [string]$BuildDirectory
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (!$BuildDirectory) { $BuildDirectory = Join-Path $root "build" }
$configArgs = @()
if ($Config) {
    $configArgs = @('--config-file', $Config)
}
foreach ($example in Get-ChildItem -LiteralPath "$root/examples" -Directory) {
    Write-Output "Compiling $($example.Name)"
    & $ArduinoCli compile @configArgs --fqbn nibo:avr:niboburger --build-path (Join-Path $BuildDirectory $example.Name) $example.FullName
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed for $($example.Name)"
    }
}

