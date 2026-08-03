@echo off
setlocal

rem Set up Qt environment
set "PATH=D:\Qt\6.11.1\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin;%PATH%"

rem Create or clean build directory
if not exist build_release mkdir build_release

rem Check if CMake needs reconfiguration
if not exist build_release\CMakeCache.txt (
    echo Configuring CMake...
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
        cd ..
        exit /b %errorlevel%
    )
    cd ..
) else (
    echo CMake already configured, skipping configure step
)

rem Build
echo Building...
cmake --build build_release
if %errorlevel% neq 0 exit /b %errorlevel%

rem Deploy Qt runtime
echo Deploying Qt runtime...
set "PATH=D:\Qt\6.11.1\mingw_64\bin;%PATH%"
windeployqt --qmldir src/ui/qml build_release/bin/VoiceCloner.exe

if not exist "build_release\bin\Qt6Core.dll" (
    echo Error: windeployqt failed to deploy Qt libraries
    exit /b 1
)

echo.
echo Build complete. Executable: build_release\bin\VoiceCloner.exe
