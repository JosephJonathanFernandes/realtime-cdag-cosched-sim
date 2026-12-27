---
name: package-milestone-review
description: >-
  Creates a clean source-only ZIP archive excluding build/ and .git/ and
  verifies its contents for external milestone code review. Use when the user
  asks for a ZIP snapshot of the repository or milestone deliverables.
---

# Package Milestone Review Archive

## Steps

1. Confirm the milestone scope is intact and run `build-and-verify` before packaging.
2. Create the archive next to the repository root (default suffix e.g. `m3`), excluding `build/`, `.git/`, and `*.zip`:
   ```powershell
   $src = (Get-Location).Path
   $zipPath = Join-Path (Split-Path $src -Parent) "cdag-cosched-sim-<label>.zip"
   if (Test-Path $zipPath) { Remove-Item -Force $zipPath }
   Add-Type -AssemblyName System.IO.Compression
   Add-Type -AssemblyName System.IO.Compression.FileSystem
   $zip = [System.IO.Compression.ZipFile]::Open($zipPath, [System.IO.Compression.ZipArchiveMode]::Create)
   try {
       $files = Get-ChildItem -Path $src -File -Recurse | Where-Object {
           $_.FullName -notmatch '\\(build|\.git)(\\|$)' -and $_.Extension -ne '.zip'
       } | Sort-Object FullName
       foreach ($f in $files) {
           $rel = ($f.FullName.Substring($src.Length + 1)) -replace '\\', '/'
           [System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, $f.FullName, $rel) | Out-Null
       }
   } finally {
       $zip.Dispose()
   }
   ```
3. Re-open the ZIP and print total size, entry count, and every entry path:
   ```powershell
   $check = [System.IO.Compression.ZipFile]::OpenRead($zipPath)
   try {
       Write-Host "ZIP: $zipPath ($((Get-Item $zipPath).Length) bytes, $($check.Entries.Count) entries)"
       $check.Entries | ForEach-Object { Write-Host "  $($_.FullName) ($($_.Length) bytes)" }
   } finally {
       $check.Dispose()
   }
   ```
4. Verify no `build/`, `.git/`, or compiled artifacts (`.exe`, `.obj`, `.a`) appear in the listing before reporting the archive path.
