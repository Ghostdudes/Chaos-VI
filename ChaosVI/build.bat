@echo off
rem Builds Chaos VI (build\ChaosVI.asi), a ViceHook plugin for GTA VI. Needs Visual Studio's C++ tools
rem (the "Desktop development with C++" workload). Then copy build\ChaosVI.asi into your game's mods folder.
setlocal
cd /d "%~dp0"
set "VICEHOOK_SDK=%~dp0..\sdk\vicehook"
set "LUASRC=%~dp0..\lua\src"
if not exist "%VICEHOOK_SDK%\inc\natives.h" (echo Can't find %VICEHOOK_SDK%\inc\natives.h & goto fail)
if not exist "%LUASRC%\lapi.c" (echo Can't find %LUASRC%\lapi.c & goto fail)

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

if not exist build mkdir build
lib /nologo /machine:x64 /def:"%VICEHOOK_SDK%\ViceHook.def" /out:build\ViceHook.lib >nul || goto fail
rem Lua 5.4.7 (lua.org, MIT) for Lua effect packs, compiled as C++ (/TP) so a Lua error unwinds as an exception.
if not exist build\lua mkdir build\lua
if not exist build\lua\lua.lib (
cl /nologo /c /TP /O2 /EHsc /MT /W0 /utf-8 /D_CRT_SECURE_NO_WARNINGS "%LUASRC%\lapi.c" "%LUASRC%\lcode.c" "%LUASRC%\lctype.c" "%LUASRC%\ldebug.c" "%LUASRC%\ldo.c" "%LUASRC%\ldump.c" "%LUASRC%\lfunc.c" "%LUASRC%\lgc.c" "%LUASRC%\llex.c" "%LUASRC%\lmem.c" "%LUASRC%\lobject.c" "%LUASRC%\lopcodes.c" "%LUASRC%\lparser.c" "%LUASRC%\lstate.c" "%LUASRC%\lstring.c" "%LUASRC%\ltable.c" "%LUASRC%\ltm.c" "%LUASRC%\lundump.c" "%LUASRC%\lvm.c" "%LUASRC%\lzio.c" "%LUASRC%\lauxlib.c" "%LUASRC%\lbaselib.c" "%LUASRC%\lcorolib.c" "%LUASRC%\lmathlib.c" "%LUASRC%\lstrlib.c" "%LUASRC%\ltablib.c" "%LUASRC%\lutf8lib.c" /Fo:build\lua\ || goto fail
lib /nologo /out:build\lua\lua.lib build\lua\*.obj >nul || goto fail
)
rem miniaudio 0.11.26 + stb_vorbis 1.25 (..\audio-lib, public domain / MIT-0) for activation sounds: built once.
if not exist "%~dp0..\audio-lib\miniaudio.h" (echo Can't find ..\audio-lib & goto fail)
if not exist build\audio mkdir build\audio
if not exist build\audio\audio_impl.obj (
cl /nologo /c /O2 /MT /W0 /utf-8 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS audio_impl.c /Fo:build\audio\ || goto fail
)
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS /I"%VICEHOOK_SDK%\inc" chaos_vi.cpp /Fo:build\ /Fe:build\ChaosVI.asi /link /NOLOGO /LIBPATH:build ViceHook.lib lua\lua.lib build\audio\audio_impl.obj user32.lib ws2_32.lib winmm.lib
if errorlevel 1 goto fail
echo Built build\ChaosVI.asi
exit /b 0
:fail
echo Build stopped.
exit /b 1
