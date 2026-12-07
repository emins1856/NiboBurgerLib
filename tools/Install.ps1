param(
    [Parameter(Mandatory = $true)]
    [string]$Sketchbook
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$board = Join-Path $Sketchbook 'hardware/nibo'
$library = Join-Path $Sketchbook 'libraries/NiboBurgerLib'
foreach ($destination in $board, $library) {
    if (Test-Path -LiteralPath $destination) {
        throw "An installation already exists at $destination. Move it out of the sketchbook before reinstalling."
    }
}

New-Item -ItemType Directory -Force (Split-Path -Parent $board), $library | Out-Null
Copy-Item -LiteralPath "$root/hardware/nibo" -Destination $board -Recurse
foreach ($item in 'src', 'examples', 'library.properties', 'README.md', 'LICENSE', 'CHANGELOG.md', 'THIRD_PARTY_NOTICES.md', 'docs') {
    Copy-Item -LiteralPath (Join-Path $root $item) -Destination $library -Recurse
}
Write-Output 'Installed board and library. Install Arduino AVR Boards 1.8.6 and restart Arduino IDE.'

