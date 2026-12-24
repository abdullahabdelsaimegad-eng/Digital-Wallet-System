
@echo off
cd /d "%~dp0"

echo ==============================
echo     DIGITAL WALLET SYSTEM
echo ==============================
echo.

echo Building project...
cmake --build build --config Debug

if errorlevel 1 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

echo.
echo Starting application...
echo.

".\build\Debug\DigitalWallet.exe"

echo.
pause
