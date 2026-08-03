@echo off
setlocal

rem Set up Qt environment (use Qt 6.11.1 which has compiled binaries)
set "PATH=D:\Qt\6.11.1\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin;%PATH%"

rem Clean and configure build directory
if exist build_release rmdir /s /q build_release
mkdir build_release
cd build_release

cmake -G "MinGW Makefiles" ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCMAKE_PREFIX_PATH=D:/Qt/6.11.1/mingw_64 ^
    -DCMAKE_C_COMPILER=D:/Qt/Tools/mingw1310_64/bin/gcc.exe ^
    -DCMAKE_CXX_COMPILER=D:/Qt/Tools/mingw1310_64/bin/g++.exe ^
    -DCMAKE_RC_COMPILER=D:/Qt/Tools/mingw1310_64/bin/windres.exe ^
    ..
if %errorlevel% neq 0 (
    echo CMake configuration failed
    exit /b %errorlevel%
)

cd ..

cmake --build build_release --config Release
if %errorlevel% neq 0 exit /b %errorlevel%

rem Run windeployqt without --qmldir and without debug tools
rem The QML files are already in the build directory from CMake
windeployqt --release --no-compiler-runtime --exclude-plugins qmltooling build_release/bin/VoiceCloner.exe

rem Remove qmltooling directory if it was still created
if exist "build_release\bin\qmltooling" rmdir /s /q "build_release\bin\qmltooling"
if exist "build_release\bin\Qt6Quick3DUtils.dll" del "build_release\bin\Qt6Quick3DUtils.dll"

rem Check if deployment actually succeeded by verifying Qt6Core.dll exists
if not exist "build_release\bin\Qt6Core.dll" (
    echo Error: windeployqt failed to deploy Qt libraries
    exit /b 1
)

"D:\ProgramData\Inno Setup 6\ISCC.exe" "installer\VoiceCloner.iss"
if %errorlevel% neq 0 exit /b %errorlevel%

echo.
echo Done. Installer is at installer\output\