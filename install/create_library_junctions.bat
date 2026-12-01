@echo off
setlocal enabledelayedexpansion

set "REPO_DIR=%~dp0"
:: Abschliessenden Backslash entfernen
if "%REPO_DIR:~-1%"=="\" set "REPO_DIR=%REPO_DIR:~0,-1%"
set "ARDUINO_LIBS=%USERPROFILE%\Documents\Arduino\libraries"

if not exist "%ARDUINO_LIBS%" mkdir "%ARDUINO_LIBS%"

echo Suche Libraries in: %REPO_DIR%
echo Zielverzeichnis:    %ARDUINO_LIBS%
echo ----------------------------------------

for /r "%REPO_DIR%" %%F in (library.properties) do (
    set "LIB_DIR=%%~dpF"
    set "LIB_DIR=!LIB_DIR:~0,-1!"
    for %%D in ("!LIB_DIR!") do set "LIB_NAME=%%~nxD"
    set "TARGET=%ARDUINO_LIBS%\!LIB_NAME!"

    if exist "!TARGET!" (
        :: Pruefen ob es bereits eine Junction (Reparse Point) ist
        fsutil reparsepoint query "!TARGET!" >nul 2>&1
        if !errorlevel! equ 0 (
            rmdir "!TARGET!"
            mklink /J "!TARGET!" "!LIB_DIR!" >nul
            echo [AKTUALISIERT] !LIB_NAME!
        ) else (
            echo [UEBERSPRUNGEN] !LIB_NAME! existiert bereits als echter Ordner!
        )
    ) else (
        mklink /J "!TARGET!" "!LIB_DIR!" >nul
        echo [VERLINKT]     !LIB_NAME!
    )
)

echo ----------------------------------------
echo Fertig!
pause
