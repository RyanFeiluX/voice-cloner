# Project Agents Configuration

## Build Tools

- **Inno Setup ISCC.exe**: `D:\ProgramData\Inno Setup 6\ISCC.exe`
- **Inno Setup Compil32.exe**: `D:\ProgramData\Inno Setup 6\Compil32.exe`

## Build Commands

- Build release: `cmake --build build_release --config Release`
- Package Qt DLLs: `windeployqt --qmldir build_release/VoiceCloner/qml build_release/bin/VoiceCloner.exe`
- Build installer: `& "D:\ProgramData\Inno Setup 6\ISCC.exe" "installer\VoiceCloner.iss"`
