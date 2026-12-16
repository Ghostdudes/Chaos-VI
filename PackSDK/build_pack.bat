@echo off
rem Builds a Chaos VI effect pack: build_pack.bat <folder>  ->  <folder>\<folder>Pack.dll, from every .cpp in the folder.
rem Then copy that DLL to mods\ChaosVI\effects\<Pack Name>\ and restart the game (or press Insert).
rem Needs Visual Studio's C++ tools (the "Desktop development with C++" workload).
setlocal
cd /d "%~dp0"
if "%~1"=="" (echo Usage: build_pack.bat ^<pack folder^>   e.g. build_pack.bat Example & goto fail)
set "PACK=%~1"
if not exist "%PACK%\*.cpp" (echo No .cpp files in %PACK% & goto fail)
set "SDK=%~dp0vicehook"

where cl >nul 2>&1 && goto have_cl
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto no_vswhere
setlocal EnableDelayedExpansion
for /f "usebackq delims=" %%I in (`""!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
endlocal & set "VCVARS=%VCVARS%"
:no_vswhere
if not defined VCVARS (echo Visual Studio's C++ compiler was not found. & goto fail)
call "%VCVARS%" >nul
where cl >nul 2>&1 || (echo cl.exe is still not available. & goto fail)
:have_cl

if not exist "%PACK%\obj" mkdir "%PACK%\obj"
lib /nologo /machine:x64 /def:"%SDK%\ViceHook.def" /out:"%PACK%\obj\ViceHook.lib" >nul || goto fail
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /I"%~dp0." /I"%SDK%\inc" "%PACK%\*.cpp" /Fo:"%PACK%\obj\\" /Fe:"%PACK%\%PACK%Pack.dll" /link /NOLOGO /LIBPATH:"%PACK%\obj" ViceHook.lib user32.lib
if errorlevel 1 goto fail
echo Built %PACK%\%PACK%Pack.dll: copy it to mods\ChaosVI\effects\%PACK%\
exit /b 0
:fail
echo Build stopped.
exit /b 1
