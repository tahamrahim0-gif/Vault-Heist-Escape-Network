@echo off
setlocal
cd /d "%~dp0"
title Vault Heist: The Escape Network - build and run

if exist "assets\.ready" goto ready
echo Extracting game assets...
copy /b /y packs\escape.part00+packs\escape.part01+packs\escape.part02+packs\escape.part03+packs\escape.part04+packs\escape.part05+packs\escape.part06+packs\escape.part07+packs\escape.part08+packs\escape.part09+packs\escape.part10+packs\escape.part11+packs\escape.part12+packs\escape.part13 escape-assets.tar.gz >nul || goto buildfail
tar -xzf escape-assets.tar.gz || goto buildfail
del escape-assets.tar.gz
type nul >assets\.ready
:ready
set "MSYS=C:\msys64"
if exist "%MSYS%\ucrt64\bin\g++.exe" set "PATH=%MSYS%\ucrt64\bin;%MSYS%\usr\bin;%PATH%"

if /i "%~1"=="rebuild" del /q VaultHeist2.exe 2>nul
if exist VaultHeist2.exe goto run

where g++ >nul 2>nul
if errorlevel 1 (
    echo.
    echo g++ was not found. Install MSYS2 ^(https://www.msys2.org^) or a MinGW g++, then run this again.
    echo.
    pause
    exit /b 1
)

set "SFML="
for %%D in ("%SFML_DIR%" "%~dp0SFML" "%~dp0SFML-3.0.2" "%~dp0SFML-3.0.0" "%~dp0SFML-2.6.2" "%~dp0SFML-2.6.1" "C:\SFML" "C:\SFML-3.0.2" "C:\SFML-2.6.2" "C:\SFML-2.6.1" "C:\Libraries\SFML" "%USERPROFILE%\SFML" "%USERPROFILE%\Downloads\SFML-3.0.2" "%USERPROFILE%\Downloads\SFML-2.6.1") do (
    if not defined SFML if exist "%%~D\include\SFML\Graphics.hpp" set "SFML=%%~D"
)

if defined SFML (
    echo Using SFML from: %SFML%
    echo Building the game ...
    g++ -std=c++17 -O2 main.cpp -o VaultHeist2.exe -I"%SFML%\include" -L"%SFML%\lib" -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
    if errorlevel 1 (
        echo No SFML audio library: building without music ...
        g++ -std=c++17 -O2 -DVH_NO_AUDIO main.cpp -o VaultHeist2.exe -I"%SFML%\include" -L"%SFML%\lib" -lsfml-graphics -lsfml-window -lsfml-system
    )
    if errorlevel 1 goto buildfail
    copy /y "%SFML%\bin\*.dll" . >nul 2>nul
    goto run
)

if exist "%MSYS%\usr\bin\pacman.exe" (
    if not exist "%MSYS%\ucrt64\include\SFML\Graphics.hpp" (
        echo Installing SFML with pacman ^(needs internet^) ...
        pacman -S --noconfirm --needed mingw-w64-ucrt-x86_64-sfml
    )
    if exist "%MSYS%\ucrt64\include\SFML\Graphics.hpp" (
        echo Building the game ...
        g++ -std=c++17 -O2 main.cpp -o VaultHeist2.exe -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
        if errorlevel 1 (
            echo No SFML audio library: building without music ...
            g++ -std=c++17 -O2 -DVH_NO_AUDIO main.cpp -o VaultHeist2.exe -lsfml-graphics -lsfml-window -lsfml-system
        )
        if errorlevel 1 goto buildfail
        goto run
    )
)

echo.
echo ================================================================
echo  SFML was not found.
echo  Easiest: install MSYS2 (https://www.msys2.org) in C:\msys64, then
echo  run this file again; it installs SFML with pacman by itself.
echo  Or: download SFML (GCC / MinGW version that matches your g++)
echo  from https://www.sfml-dev.org/download/ , unzip it next to run.bat
echo  as a folder named  SFML  so that SFML\include\SFML\Graphics.hpp
echo  exists, and run this file again. Or set SFML_DIR to that folder.
echo ================================================================
echo.
pause
exit /b 1

:buildfail
echo.
echo Build failed. Read the errors above.
pause
exit /b 1

:run
echo Starting Vault Heist: The Escape Network ...
VaultHeist2.exe
if errorlevel 1 (
    echo.
    echo The game exited with an error. If a DLL is missing, copy the .dll files from SFML\bin next to VaultHeist2.exe.
    pause
)
endlocal
