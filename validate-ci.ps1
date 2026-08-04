# Simulate CI Build Validation Script
# This script validates the key steps in build.yml locally

Write-Host "========== VoiceCloner CI Build Validation ==========" -ForegroundColor Cyan
Write-Host ""

$errors = @()
$warnings = @()

# Step 0: Check prerequisites
Write-Host "[0] Checking prerequisites..." -ForegroundColor Yellow

# Check Chocolatey
if (Get-Command choco -ErrorAction SilentlyContinue) {
    Write-Host "    Chocolatey: OK" -ForegroundColor Green
} else {
    Write-Host "    Chocolatey: NOT FOUND (will be available in CI via windows-latest)" -ForegroundColor Yellow
    $warnings += "Chocolatey not available locally (will be available in CI)"
}

# Check Git
if (Get-Command git -ErrorAction SilentlyContinue) {
    Write-Host "    Git: OK" -ForegroundColor Green
} else {
    Write-Host "    Git: NOT FOUND" -ForegroundColor Red
    $errors += "Git not available"
}

# Check CMake
if (Get-Command cmake -ErrorAction SilentlyContinue) {
    Write-Host "    CMake: OK" -ForegroundColor Green
} else {
    Write-Host "    CMake: NOT FOUND" -ForegroundColor Red
    $errors += "CMake not available"
}

# Step 1: Verify FFmpeg tools directory completeness
Write-Host ""
Write-Host "[1] Verifying FFmpeg tools directory..." -ForegroundColor Yellow
$toolsDir = "d:\src\voice-cloner\tools"
$requiredFiles = @(
    "ffmpeg.exe",
    "ffprobe.exe",
    "avcodec-61.dll",
    "avformat-61.dll",
    "avutil-59.dll",
    "avdevice-61.dll",
    "avfilter-10.dll",
    "postproc-58.dll",
    "swresample-5.dll",
    "swscale-8.dll"
)
if (Test-Path $toolsDir) {
    $allFound = $true
    foreach ($file in $requiredFiles) {
        $path = Join-Path $toolsDir $file
        if (Test-Path $path) {
            Write-Host "    [OK] $file" -ForegroundColor Green
        } else {
            Write-Host "    [MISSING] $file" -ForegroundColor Red
            $allFound = $false
            $errors += "Missing FFmpeg tool: $file"
        }
    }
    if ($allFound) {
        Write-Host "    FFmpeg tools: OK (all required files present for Git commit)" -ForegroundColor Green
    }
} else {
    Write-Host "    Directory not found!" -ForegroundColor Red
    $errors += "tools/ directory not found"
}

# Step 2: Verify FFmpeg executable versions match
Write-Host ""
Write-Host "[2] Verifying FFmpeg executable versions..." -ForegroundColor Yellow
$ffmpegExe = Join-Path $toolsDir "ffmpeg.exe"
$ffprobeExe = Join-Path $toolsDir "ffprobe.exe"
if (Test-Path $ffmpegExe) {
    $version = & $ffmpegExe -version 2>&1 | Select-Object -First 1
    Write-Host "    ffmpeg: $version" -ForegroundColor Gray
    if ($version -match "7\.") {
        Write-Host "    Version: OK (FFmpeg 7.x series)" -ForegroundColor Green
    } else {
        Write-Host "    Version: WARNING (not FFmpeg 7.x, may have different DLL versions)" -ForegroundColor Yellow
    }
}
if (Test-Path $ffprobeExe) {
    $version = & $ffprobeExe -version 2>&1 | Select-Object -First 1
    Write-Host "    ffprobe: $version" -ForegroundColor Gray
}

# Step 3: Verify MinGW windres
Write-Host ""
Write-Host "[3] Verifying MinGW windres..." -ForegroundColor Yellow
$windresPaths = @(
    "D:\Qt\Tools\mingw1310_64\bin\windres.exe",
    "D:\Qt\6.11.1\mingw_64\bin\windres.exe"
)
$windresFound = $false
foreach ($p in $windresPaths) {
    if (Test-Path $p) {
        Write-Host "    windres: OK ($p)" -ForegroundColor Green
        $windresFound = $true
        break
    }
}
if (-not $windresFound) {
    $windres = Get-Command windres -ErrorAction SilentlyContinue
    if ($windres) {
        Write-Host "    windres: OK (in PATH: $($windres.Source))" -ForegroundColor Green
        $windresFound = $true
    }
}
if (-not $windresFound) {
    Write-Host "    windres: NOT FOUND" -ForegroundColor Red
    $errors += "windres not found (CI will find it via Find MinGW step)"
}

# Step 4: Verify CMakeLists.txt modification
Write-Host ""
Write-Host "[4] Verifying CMakeLists.txt modification..." -ForegroundColor Yellow
$cmakeLists = "d:\src\voice-cloner\CMakeLists.txt"
if (Test-Path $cmakeLists) {
    $content = Get-Content $cmakeLists -Raw
    if ($content -match "WINDRES_PATH" -or $content -match "find_program.*windres") {
        Write-Host "    CMakeLists.txt: OK (updated to use environment variable)" -ForegroundColor Green
    } else {
        Write-Host "    CMakeLists.txt: WARNING (may still have hardcoded path)" -ForegroundColor Yellow
        $warnings += "CMakeLists.txt may still have hardcoded windres path"
    }
}

# Step 5: Verify build.yml structure
Write-Host ""
Write-Host "[5] Verifying build.yml structure..." -ForegroundColor Yellow
$buildYml = "d:\src\voice-cloner\.github\workflows\build.yml"
if (Test-Path $buildYml) {
    $content = Get-Content $buildYml -Raw
    
    $checks = @(
        @{Name = "Trigger (tags)"; Pattern = "tags.*\[\s*'v\*'\s*\]"},
        @{Name = "Trigger (workflow_dispatch)"; Pattern = "workflow_dispatch"},
        @{Name = "Permissions (contents: write)"; Pattern = "contents.*:\s*write"},
        @{Name = "Install Qt step"; Pattern = "Jimver/install-qt-action"},
        @{Name = "Install MinGW step"; Pattern = "choco install mingw"},
        @{Name = "Find MinGW step"; Pattern = "find-mingw"},
        @{Name = "Verify FFmpeg Tools step"; Pattern = "Verify FFmpeg Tools"},
        @{Name = "Configure CMake step"; Pattern = "Configure CMake"},
        @{Name = "Build step"; Pattern = "cmake --build"},
        @{Name = "Deploy Qt step"; Pattern = "windeployqt"},
        @{Name = "Create Installer step"; Pattern = "ISCC"},
        @{Name = "Generate changelog step"; Pattern = "Generate changelog"},
        @{Name = "Create Release step"; Pattern = "softprops/action-gh-release"}
    )
    
    foreach ($check in $checks) {
        if ($content -match $check.Pattern) {
            Write-Host "    $($check.Name): OK" -ForegroundColor Green
        } else {
            Write-Host "    $($check.Name): MISSING" -ForegroundColor Red
            $errors += "$($check.Name) missing from build.yml"
        }
    }
}

# Step 6: Verify FFmpeg DLL version compatibility
Write-Host ""
Write-Host "[6] Verifying FFmpeg DLL versions..." -ForegroundColor Yellow
if (Test-Path $toolsDir) {
    $dllChecks = @(
        @{Name = "avcodec-61.dll"; Pattern = "avcodec-61"},
        @{Name = "avformat-61.dll"; Pattern = "avformat-61"},
        @{Name = "avutil-59.dll"; Pattern = "avutil-59"},
        @{Name = "avdevice-61.dll"; Pattern = "avdevice-61"},
        @{Name = "avfilter-10.dll"; Pattern = "avfilter-10"},
        @{Name = "swresample-5.dll"; Pattern = "swresample-5"},
        @{Name = "swscale-8.dll"; Pattern = "swscale-8"}
    )
    
    foreach ($check in $dllChecks) {
        $matchingFiles = Get-ChildItem "$toolsDir\$($check.Pattern)*.dll" -ErrorAction SilentlyContinue
        if ($matchingFiles) {
            Write-Host "    $($check.Name): OK" -ForegroundColor Green
        } else {
            Write-Host "    $($check.Name): MISSING" -ForegroundColor Red
            $errors += "$($check.Name) missing in tools directory"
        }
    }
}

# Summary
Write-Host ""
Write-Host "========== Validation Summary ==========" -ForegroundColor Cyan
Write-Host ""

if ($errors.Count -gt 0) {
    Write-Host "Errors ($($errors.Count)):" -ForegroundColor Red
    foreach ($err in $errors) {
        Write-Host "  ✗ $err" -ForegroundColor Red
    }
    Write-Host ""
}

if ($warnings.Count -gt 0) {
    Write-Host "Warnings ($($warnings.Count)):" -ForegroundColor Yellow
    foreach ($warn in $warnings) {
        Write-Host "  ⚠ $warn" -ForegroundColor Yellow
    }
    Write-Host ""
}

if ($errors.Count -eq 0) {
    Write-Host "✅ VALIDATION PASSED! build.yml should work in CI." -ForegroundColor Green
    Write-Host ""
    Write-Host "Note: Warnings indicate items that are local-missing but will be" -ForegroundColor Gray
    Write-Host "handled in CI (choco packages, downloaded files, etc.)" -ForegroundColor Gray
} else {
    Write-Host "❌ VALIDATION FAILED. Please fix the errors above." -ForegroundColor Red
}
