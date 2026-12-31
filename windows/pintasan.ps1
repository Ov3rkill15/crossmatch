# Membuat pintasan Crossmatch di desktop Windows. Jendelanya terbuka tanpa terminal.
# Pakai: powershell -ExecutionPolicy Bypass -File pintasan.ps1 [-Distro Ubuntu-24.04] [-Program ~/.local/bin/crossmatch]
param([string]$Distro = "Ubuntu-24.04", [string]$Program = "~/.local/bin/crossmatch")
$ErrorActionPreference = "Stop"
$wslg = Join-Path $env:ProgramFiles "WSL\wslg.exe"
if (-not (Test-Path $wslg)) { $wslg = Join-Path $env:SystemRoot "System32\wslg.exe" }
if (-not (Test-Path $wslg)) { throw "wslg.exe tidak ditemukan. Perbarui WSL dengan: wsl --update" }

# Ikonnya disalin ke sisi Windows supaya tampil walau WSL sedang mati.
$folder = Join-Path $env:USERPROFILE ".crossmatch"
New-Item -ItemType Directory -Force $folder | Out-Null
$icon = Join-Path $folder "crossmatch.ico"
Copy-Item (Join-Path $PSScriptRoot "crossmatch.ico") $icon -Force

$path = Join-Path ([Environment]::GetFolderPath("Desktop")) "Crossmatch.lnk"
$link = (New-Object -ComObject WScript.Shell).CreateShortcut($path)
$link.TargetPath = $wslg
# Shell login dipakai supaya claude, codex, agy, dan blood ditemukan di PATH.
$link.Arguments = "-d $Distro --cd ~ -- bash -lc `"exec $Program gui`""
$link.IconLocation = "$icon,0"
$link.Description = "Crossmatch"
$link.Save()
"Pintasan dibuat: $path"
