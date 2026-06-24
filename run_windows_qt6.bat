@echo off
setlocal

echo ===== Run CafeProject Qt v2.6.0 - Windows MinGW =====

cd /d "%~dp0"

set "QT_PATH=C:\msys64\mingw64"
set "MINGW_PATH=C:\msys64\mingw64"
set "PATH=%QT_PATH%\bin;%MINGW_PATH%\bin;%PATH%"

if not exist "build\CafeProjectQt.exe" (
    echo Loi: chua thay build\CafeProjectQt.exe
    echo Hay chay build_windows_qt6.bat truoc.
    pause
    exit /b 1
)

build\CafeProjectQt.exe
endlocal
