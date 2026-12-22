@echo off
setlocal
cd /d "%~dp0"
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;%PATH%"
echo Building the Section 7 tests ...
g++ -std=c++11 -O2 tests\tests.cpp -o tests.exe
if errorlevel 1 (
    echo Build failed.
    pause
    exit /b 1
)
tests.exe
echo.
echo Results are in TEST_REPORT.md and EXECUTION_EVIDENCE.txt
pause
endlocal
