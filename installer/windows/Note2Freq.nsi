; Note2Freq VST3 installer (NSIS). Windows has no AU format, so there's no plugin-type choice
; here — VST3 only, installed to the shared system VST3 folder.
;
; Build with (from repo root, after building Note2Freq_VST3):
;   makensis /DVERSION=1.0.0 /DARTEFACTS_DIR=build\Note2Freq_artefacts\Release\VST3 installer\windows\Note2Freq.nsi
;
; ARTEFACTS_DIR should point at the directory CONTAINING Note2Freq.vst3 (i.e. the VST3 release
; output folder), not Note2Freq.vst3 itself.

!ifndef VERSION
  !define VERSION "0.0.0"
!endif
!ifndef ARTEFACTS_DIR
  !define ARTEFACTS_DIR "..\..\build\Note2Freq_artefacts\Release\VST3"
!endif

Name "Note2Freq"
OutFile "Note2Freq-Windows-v${VERSION}-Installer.exe"
InstallDir "$COMMONFILES64\VST3"
RequestExecutionLevel admin
SetCompressor /SOLID lzma

Page directory
Page instfiles
UninstPage uninstConfirm
UninstPage instfiles

Section "Note2Freq VST3 Plugin" SecVST3
    SetOutPath "$INSTDIR\Note2Freq.vst3"
    File /r "${ARTEFACTS_DIR}\Note2Freq.vst3\*.*"

    WriteUninstaller "$INSTDIR\Note2Freq.vst3\Uninstall-Note2Freq.exe"

    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Note2Freq" \
        "DisplayName" "Note2Freq VST3"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Note2Freq" \
        "UninstallString" "$INSTDIR\Note2Freq.vst3\Uninstall-Note2Freq.exe"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Note2Freq" \
        "DisplayVersion" "${VERSION}"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Note2Freq" \
        "Publisher" "Leigh Pierce"
SectionEnd

Section "Uninstall"
    RMDir /r "$INSTDIR\Note2Freq.vst3"
    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Note2Freq"
SectionEnd
