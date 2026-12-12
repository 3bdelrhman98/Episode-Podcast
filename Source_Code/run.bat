@echo off
setlocal
cd /d "%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSDIR="
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if defined VSDIR goto msvc
where g++ >nul 2>nul
if not errorlevel 1 goto gpp
echo No C++ compiler found. Install Visual Studio with "Desktop development with C++".
pause
exit /b 1

:msvc
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cl /nologo /W3 /EHsc /utf-8 PodcastPlayer_clean.cpp /Fe:PodcastPlayer_clean.exe
if errorlevel 1 goto failed
del PodcastPlayer_clean.obj >nul 2>nul
goto start

:gpp
g++ -std=c++11 -Wall -Wextra -o PodcastPlayer_clean.exe PodcastPlayer_clean.cpp
if errorlevel 1 goto failed

:start
if /i "%~1"=="build" exit /b 0
cls
.\PodcastPlayer_clean.exe
pause
exit /b 0

:failed
echo.
echo Build failed. If the error is LNK1104, close the running program and try again.
pause
exit /b 1
