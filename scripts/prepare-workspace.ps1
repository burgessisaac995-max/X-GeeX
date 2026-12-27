[CmdletBinding()]
param(
    [string]$Downloads = (Join-Path $HOME "Downloads"),
    [string]$Workspace = (Split-Path -Parent $PSScriptRoot)
)

$ErrorActionPreference = "Stop"

$isoName = "geexbox-1.0-en.i386.iso"
$patchName = "linux-2.6.16-xbox.patch.gz"
$isoPath = Join-Path $Downloads $isoName
$patchPath = Join-Path $Downloads $patchName

foreach ($required in @($isoPath, $patchPath)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) {
        throw "Required input not found: $required"
    }
}

$buildRoot = Join-Path $Workspace "build"
$inputDir = Join-Path $buildRoot "inputs"
$isoRoot = Join-Path $buildRoot "iso-root"
$patchDir = Join-Path $buildRoot "patches"

New-Item -ItemType Directory -Force -Path $inputDir, $isoRoot, $patchDir | Out-Null

$localIso = Join-Path $inputDir $isoName
$localPatch = Join-Path $inputDir $patchName
Copy-Item -LiteralPath $isoPath -Destination $localIso -Force
Copy-Item -LiteralPath $patchPath -Destination $localPatch -Force

$tar = Get-Command tar.exe -ErrorAction SilentlyContinue
if (-not $tar) {
    throw "Windows tar.exe is required to extract the ISO filesystem."
}

Write-Host "Extracting the original ISO into $isoRoot"
& $tar.Source -xf $localIso -C $isoRoot
if ($LASTEXITCODE -ne 0) {
    throw "ISO extraction failed with exit code $LASTEXITCODE"
}

$expandedPatch = Join-Path $patchDir "linux-2.6.16-xbox.patch"
$source = [System.IO.File]::OpenRead($localPatch)
try {
    $gzip = [System.IO.Compression.GzipStream]::new(
        $source,
        [System.IO.Compression.CompressionMode]::Decompress
    )
    try {
        $destination = [System.IO.File]::Create($expandedPatch)
        try {
            $gzip.CopyTo($destination)
        }
        finally {
            $destination.Dispose()
        }
    }
    finally {
        $gzip.Dispose()
    }
}
finally {
    $source.Dispose()
}

$isoHash = (Get-FileHash -LiteralPath $localIso -Algorithm SHA256).Hash.ToLowerInvariant()
$patchHash = (Get-FileHash -LiteralPath $localPatch -Algorithm SHA256).Hash.ToLowerInvariant()
$expandedHash = (Get-FileHash -LiteralPath $expandedPatch -Algorithm SHA256).Hash.ToLowerInvariant()

$manifest = [ordered]@{
    prepared_utc = [DateTime]::UtcNow.ToString("o")
    inputs = @(
        [ordered]@{ name = $isoName; bytes = (Get-Item $localIso).Length; sha256 = $isoHash }
        [ordered]@{ name = $patchName; bytes = (Get-Item $localPatch).Length; sha256 = $patchHash }
    )
    expanded_patch = [ordered]@{
        name = [IO.Path]::GetFileName($expandedPatch)
        bytes = (Get-Item $expandedPatch).Length
        sha256 = $expandedHash
    }
    iso_root = $isoRoot
    note = "Staging only. Kernel patch application and Xbox image generation are separate, unverified steps."
}

$manifestPath = Join-Path $buildRoot "manifest.json"
$manifest | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath $manifestPath -Encoding UTF8

Write-Host ""
Write-Host "Workspace prepared."
Write-Host "ISO root:       $isoRoot"
Write-Host "Expanded patch: $expandedPatch"
Write-Host "Manifest:       $manifestPath"
Write-Host ""
Write-Host "No source files or original Downloads files were modified."
