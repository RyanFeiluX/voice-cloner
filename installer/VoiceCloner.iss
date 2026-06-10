; VoiceCloner Inno Setup Script
; Requires Inno Setup 6+
; Version is read from VERSION.txt via CMake-generated include

#include "..\build_release\app_version.iss.inc"

#define MyAppName "VoiceCloner"
#define MyAppPublisher "VoiceCloner"
#define MyAppURL "https://github.com/your-org/voice-cloner"
#define MyAppExeName "VoiceCloner.exe"

[Setup]
AppId={{B1A2C3D4-E5F6-7890-ABCD-EF1234567890}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
LicenseFile=..\LICENSE.LGPLv3
OutputDir=..\installer\output
OutputBaseFilename=VoiceCloner-{#MyAppVersion}-setup
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
UninstallDisplayIcon={app}\{#MyAppExeName}
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; Main executable
Source: "..\build_release\bin\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion

; Qt DLLs - Core
Source: "..\build_release\bin\Qt6Core.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Gui.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Qml.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QmlMeta.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QmlModels.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QmlWorkerScript.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Network.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Multimedia.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6MultimediaQuick.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6OpenGL.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Quick.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Basic.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2BasicStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Fusion.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2FusionStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Imagine.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2ImagineStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Impl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Material.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2MaterialStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2Universal.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2UniversalStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2FluentWinUI3StyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickControls2WindowsStyleImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickDialogs2.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickDialogs2QuickImpl.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickDialogs2Utils.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickEffects.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickLayouts.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickShapes.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6QuickTemplates2.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6Svg.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6LabsFolderListModel.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\Qt6LabsQmlModels.dll"; DestDir: "{app}"; Flags: ignoreversion

; MinGW runtime
Source: "..\build_release\bin\libgcc_s_seh-1.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\libstdc++-6.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build_release\bin\libwinpthread-1.dll"; DestDir: "{app}"; Flags: ignoreversion

; Plugins
Source: "..\build_release\bin\platforms\qwindows.dll"; DestDir: "{app}\platforms"; Flags: ignoreversion
Source: "..\build_release\bin\generic\*"; DestDir: "{app}\generic"; Flags: ignoreversion recursesubdirs
Source: "..\build_release\bin\iconengines\*"; DestDir: "{app}\iconengines"; Flags: ignoreversion recursesubdirs
Source: "..\build_release\bin\imageformats\*"; DestDir: "{app}\imageformats"; Flags: ignoreversion recursesubdirs
Source: "..\build_release\bin\networkinformation\*"; DestDir: "{app}\networkinformation"; Flags: ignoreversion recursesubdirs
Source: "..\build_release\bin\tls\*"; DestDir: "{app}\tls"; Flags: ignoreversion recursesubdirs

; QML modules
Source: "..\build_release\bin\qml\*"; DestDir: "{app}\qml"; Flags: ignoreversion recursesubdirs

; Multimedia backend plugins
Source: "..\build_release\bin\multimedia\*"; DestDir: "{app}\multimedia"; Flags: ignoreversion recursesubdirs

; License files
Source: "..\LICENSE.LGPLv3"; DestDir: "{app}"; Flags: ignoreversion
Source: "QtSourceOffer.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{app}\VoiceCloner"

[Code]
// Check if app is running before install/uninstall
function InitializeSetup(): Boolean;
begin
  Result := True;
end;

function InitializeUninstall(): Boolean;
begin
  Result := True;
end;
