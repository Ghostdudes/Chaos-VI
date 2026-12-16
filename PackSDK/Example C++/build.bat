@echo off
rem Builds this pack: every .cpp in this folder into ExamplePack.dll, right here, ready for Chaos VI.
rem Needs Visual Studio's C++ tools (the "Desktop development with C++" workload). Close the game first: while it
rem runs, the DLL is in use and can't be replaced. Then start the game (or press Insert to reload the plugins).
rem
rem To make your own pack: copy this whole folder into mods\ChaosVI\effects\ under a new name (the folder's name is
rem the pack's name), change the .cpp files, and run its build.bat. The headers it needs are in the sdk folder.
setlocal
cd /d "%~dp0"
rem The headers: an sdk folder beside this file, or (in the source repository) the Pack SDK folder above it.
set "SDK=sdk"
if not exist "sdk\chaosvi_pack.h" set "SDK=.."
set "OUT=ExamplePack.dll"
if not exist "*.cpp" (echo No .cpp files here. & goto fail)

where cl >nul 2>&1 && goto have_cl
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto no_vswhere
setlocal EnableDelayedExpansion
for /f "usebackq delims=" %%I in (`""!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
endlocal & set "VCVARS=%VCVARS%"
:no_vswhere
if not defined VCVARS (echo Visual Studio's C++ compiler was not found. Install the "Desktop development with C++" workload. & goto fail)
call "%VCVARS%" >nul
where cl >nul 2>&1 || (echo cl.exe is still not available. & goto fail)
:have_cl

if not exist obj mkdir obj
lib /nologo /machine:x64 /def:"%SDK%\vicehook\ViceHook.def" /out:obj\ViceHook.lib >nul || goto fail
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /I"%SDK%" /I"%SDK%\vicehook\inc" *.cpp /Fo:obj\ /Fe:obj\%OUT% /link /NOLOGO /LIBPATH:obj ViceHook.lib user32.lib
if errorlevel 1 goto fail
copy /y obj\%OUT% %OUT% >nul || (echo Couldn't replace %OUT%: is the game still running? & goto fail)
echo Built %OUT%. Start the game, or press Insert to reload the plugins.
set "RC=0"
goto end
:fail
echo Build stopped.
set "RC=1"
:end
if "%~1"=="" pause
exit /b %RC%
