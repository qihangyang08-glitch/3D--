; 3D 狂暴牢八 —— Inno Setup 6 脚本
; 安装到当前用户目录，不需要管理员权限。

#define MyAppName "3D 狂暴牢八"
#define MyAppVersion "1.2"
#define MyAppPublisher "Yang Qihang"
#define MyAppURL "https://github.com/qihangyang08-glitch/3D--"
#define MyAppExeName "3D.exe"

[Setup]
AppId={{8E3C2A9F-6B1D-4D7A-9C2E-3F4A5B6C7D8E}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={localappdata}\Programs\3D狂暴牢八
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
OutputDir=..\release
OutputBaseFilename=3D狂暴牢八_Setup_v{#MyAppVersion}
SetupIconFile=..\icon.ico
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
MinVersion=10.0
UninstallDisplayIcon={app}\{#MyAppExeName}
VersionInfoVersion=1.2.0.0
VersionInfoCompany={#MyAppPublisher}
VersionInfoDescription={#MyAppName} Setup
CloseApplications=yes
RestartApplications=no
InfoBeforeFile=安装说明.txt
ShowLanguageDialog=no

[Languages]
Name: "chinesesimp"; MessagesFile: "ChineseSimplified.isl"

[Tasks]
Name: "desktopicon"; Description: "创建桌面快捷方式"; GroupDescription: "附加任务："; Flags: unchecked

[Files]
Source: "..\bin\mingw-x64\Release\3D.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\cover.jpg"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\KOMARI.jpg"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\YAKISHIO.jpg"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\YANAMI.jpg"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\牢八.png"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\老八.mp3"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\docs\map.png"; DestDir: "{app}\docs"; Flags: ignoreversion
Source: "安装说明.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"
Name: "{group}\卸载 {#MyAppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "启动 {#MyAppName}"; Flags: nowait postinstall skipifsilent
