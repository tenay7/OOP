@echo off
setlocal
cd /d "%~dp0"

echo === Configure ===
cmake -S . -B build
if errorlevel 1 goto :fail

echo === Build ===
cmake --build build --config Release
if errorlevel 1 goto :fail

echo === Run ===
.\build\Release\game.exe
goto :end

:fail
echo.
echo BUILD FAILED!
pause
exit /b 1

:end
endlocal
