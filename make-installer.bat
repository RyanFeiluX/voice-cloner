@echo off
cmake --build build_release --config Release
if %errorlevel% neq 0 exit /b %errorlevel%

rem windeployqt may return non-zero due to QML import scanner warnings
rem but it still completes successfully - check if files were deployed
windeployqt --qmldir build_release/VoiceCloner/qml build_release/bin/VoiceCloner.exe

rem Check if deployment actually succeeded by verifying Qt6Core.dll exists
if not exist "build_release\bin\Qt6Core.dll" (
    echo Error: windeployqt failed to deploy Qt libraries
    exit /b 1
)

"D:\ProgramData\Inno Setup 6\ISCC.exe" "installer\VoiceCloner.iss"
if %errorlevel% neq 0 exit /b %errorlevel%

echo.
echo Done. Installer is at installer\output\