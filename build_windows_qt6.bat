@echo off
setlocal enabledelayedexpansion

echo ===== Build CafeProject Qt v2.6.0 - Windows MinGW =====

cd /d "%~dp0"

set "QT_PATH=C:\msys64\mingw64"
set "MINGW_PATH=C:\msys64\mingw64"

if not exist "%QT_PATH%" (
    echo Loi: khong thay QT_PATH=%QT_PATH%
    echo Hay sua build_windows_qt6.bat cho dung thu muc Qt cua ban.
    pause
    exit /b 1
)

if not exist "%MINGW_PATH%" (
    echo Loi: khong thay MINGW_PATH=%MINGW_PATH%
    echo Hay sua build_windows_qt6.bat cho dung thu muc MinGW cua ban.
    pause
    exit /b 1
)

set "PATH=%QT_PATH%\bin;%MINGW_PATH%\bin;%PATH%"
set "CMAKE_PREFIX_PATH=%QT_PATH%"

echo [1/4] Check Qt...
"%QT_PATH%\bin\qmake.exe" --version

echo.
echo [2/4] Check compiler...
g++ --version

echo.
echo [3/4] Configure CMake...
if exist build (
    rmdir /s /q build
)

cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="%QT_PATH%" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo.
    echo BUILD BI LOI O BUOC CMAKE CONFIGURE.
    pause
    exit /b 1
)

echo.
echo [4/4] Build project...
cmake --build build --config Release
if errorlevel 1 (
    echo.
    echo BUILD BI LOI O BUOC COMPILE.
    pause
    exit /b 1
)

echo.
echo Build thanh cong.
echo Chay app bang: run_windows_qt6.bat
pause
