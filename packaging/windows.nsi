Unicode True
!ifndef LEXODROM_VERSION
    !error "Pass LEXODROM_VERSION from VERSION"
!endif
!include "MUI2.nsh"
!include "x64.nsh"

Name "Lexodrom VST3 (${EDITION})"
OutFile "${ARTIFACT}"
InstallDir "$COMMONFILES64\VST3\Lexodrom.vst3"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
VIProductVersion "${LEXODROM_VERSION}.0"
VIAddVersionKey "ProductName" "Lexodrom VST3"
VIAddVersionKey "FileDescription" "Lexodrom VST3 (${EDITION}) Setup"
VIAddVersionKey "FileVersion" "${LEXODROM_VERSION}"
VIAddVersionKey "LegalCopyright" ""

!define VST_ROOT "$COMMONFILES64\VST3"
!define BUNDLE_DIR "${VST_ROOT}\Lexodrom.vst3"
!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\LexodromVST3"

Var Stage
Var Backup
!define MUI_WELCOMEPAGE_TEXT "${WELCOME_TEXT}$\r$\n$\r$\nClose your DAW before installing. Lexodrom installs in the system VST3 folder."
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

!macro SetupInit
    ${IfNot} ${RunningX64}
        MessageBox MB_ICONSTOP "Lexodrom requires 64-bit Windows." /SD IDOK
        SetErrorLevel 1
        Abort
    ${EndIf}
    System::Call 'kernel32::CreateMutexW(p 0, i 0, w "Global\LexodromVST3Setup") p .r0 ?e'
    Pop $1
    ${If} $0 == 0
    ${OrIf} $1 == 183
        MessageBox MB_ICONSTOP "Close the other Lexodrom setup window first." /SD IDOK
        SetErrorLevel 1
        Abort
    ${EndIf}
    SetRegView 64
    StrCpy $INSTDIR "${BUNDLE_DIR}"
!macroend

Function .onInit
    !insertmacro SetupInit
FunctionEnd

Function un.onInit
    !insertmacro SetupInit
FunctionEnd

Section "Lexodrom VST3"
    ClearErrors
    CreateDirectory "${VST_ROOT}"
    GetTempFileName $Stage "${VST_ROOT}"
    IfErrors failure
    Delete "$Stage"
    SetOutPath "$Stage"
    IfErrors cleanup
    File /r "${PAYLOAD}/*"
    IfErrors cleanup
    WriteUninstaller "$Stage\Uninstall Lexodrom.exe"
    IfErrors cleanup
    SetOutPath "$TEMP"

    IfFileExists "$INSTDIR" 0 publish
    ClearErrors
    GetTempFileName $Backup "${VST_ROOT}"
    IfErrors cleanup
    Delete "$Backup"
    Rename "$INSTDIR" "$Backup"
    IfErrors cleanup

publish:
    ClearErrors
    Rename "$Stage" "$INSTDIR"
    IfErrors rollback
    ${If} $Backup != ""
        RMDir /r "$Backup"
    ${EndIf}
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayName" "Lexodrom VST3 (${EDITION})"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayVersion" "${LEXODROM_VERSION}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\Uninstall Lexodrom.exe"'
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoRepair" 1
    Goto done

rollback:
    ${If} $Backup != ""
        Rename "$Backup" "$INSTDIR"
    ${EndIf}
cleanup:
    SetOutPath "$TEMP"
    RMDir /r "$Stage"
failure:
    MessageBox MB_ICONSTOP "Lexodrom could not install. Close any DAW or scanner using it and try again." /SD IDOK
    SetErrorLevel 1
    Abort
done:
SectionEnd

Section "Uninstall"
    SetOutPath "$TEMP"
    IfFileExists "$INSTDIR\Contents\x86_64-win\Lexodrom.vst3" 0 cleanup_registration
    ClearErrors
    GetTempFileName $Stage "${VST_ROOT}"
    IfErrors uninstall_failed
    Delete "$Stage"
    Rename "$INSTDIR" "$Stage"
    IfErrors uninstall_failed
    RMDir /r "$Stage"
cleanup_registration:
    DeleteRegKey HKLM "${UNINSTALL_KEY}"
    Goto uninstalled
uninstall_failed:
    MessageBox MB_ICONSTOP "Close your DAW before uninstalling Lexodrom." /SD IDOK
    SetErrorLevel 1
    Abort
uninstalled:
SectionEnd
