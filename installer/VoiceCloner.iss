#include "..\build_release\app_version.iss.inc"

[Setup]
AppId={{C4F5E6D7-8A9B-4C2D-8E3F-1A5B7C9D0E2F}
AppName=VoiceCloner
AppVersion={#MyAppVersion}
AppPublisher=VoiceCloner
AppPublisherURL=https://github.com/
AppSupportURL=https://github.com/
AppUpdatesURL=https://github.com/
DefaultDirName={autopf}\VoiceCloner
DefaultGroupName=VoiceCloner
AllowNoIcons=no
OutputDir=output
OutputBaseFilename=VoiceCloner-{#MyAppVersion}-setup
SetupIconFile=..\src\ui\resources\icons\app.ico
Compression=lzma2/ultra
SolidCompression=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "..\build_release\bin\VoiceCloner.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\ffmpeg.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\ffprobe.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\*.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\translations\*.qm"; DestDir: "{app}\translations"; Flags: ignoreversion
Source: "..\build_release\bin\platforms\*"; DestDir: "{app}\platforms"; Flags: ignoreversion
Source: "..\build_release\bin\qml\**"; DestDir: "{app}\qml"; Flags: ignoreversion recursesubdirs createallsubdirs; Excludes: "*.debug"
Source: "..\build_release\bin\imageformats\*"; DestDir: "{app}\imageformats"; Flags: ignoreversion
Source: "..\build_release\bin\iconengines\*"; DestDir: "{app}\iconengines"; Flags: ignoreversion
Source: "..\build_release\bin\multimedia\*"; DestDir: "{app}\multimedia"; Flags: ignoreversion
Source: "..\build_release\bin\networkinformation\*"; DestDir: "{app}\networkinformation"; Flags: ignoreversion
Source: "..\build_release\bin\tls\*"; DestDir: "{app}\tls"; Flags: ignoreversion
Source: "..\build_release\bin\generic\*"; DestDir: "{app}\generic"; Flags: ignoreversion

[Icons]
Name: "{commonprograms}\VoiceCloner"; Filename: "{app}\VoiceCloner.exe"
Name: "{commonprograms}\Uninstall VoiceCloner"; Filename: "{uninstallexe}"
Name: "{commondesktop}\VoiceCloner"; Filename: "{app}\VoiceCloner.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\VoiceCloner.exe"; Description: "{cm:LaunchProgram,VoiceCloner}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{app}"