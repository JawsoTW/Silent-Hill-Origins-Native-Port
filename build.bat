@echo off
rem sho-origins-native build (Windows). Log: build\build_console.log
rem   runtime\ + base\patches + ports -> sho.exe, the game from its hand-written code (decomp\) (port 5559).
rem   build.bat   (no ELF is needed to build since port 5556)
rem   build.bat "D:\Games\Silent Hill Origins.iso"   or drop the .iso on build.bat: keeps it as the game's disc (7400)
rem   Each step shows on screen as "[N/5] name  percent  time"; the full output goes to the log (tools\run_step.py).
rem
rem   Nothing needs installing (port 2200). The first run downloads into .tools (about 280 MB, once):
rem     llvm-mingw 20261117 (Clang 23 for Windows; it brings its own Python, make and sh, used for the build steps
rem     and for FFmpeg's MPEG-2 decoder), CMake 3.31.12, Ninja 1.13.2, and MinGit 2.56.1 only if git is not
rem     installed. Each download is checked against its SHA-256. The Clang build lives in .tools\out-clang.
rem   set MSVC=1 first for the old way: Visual Studio (cl, its cmake and ninja) and .tools\out, as before 2200.
rem
rem   Build type: RelWithDebInfo with plain -O2 (MSVC: /O2 /Ob1) and no debug info, like the old project. CMake's
rem   Release type adds whole-program optimization: over 9,000 files that link ran over an hour on every rebuild.
setlocal
cd /d "%~dp0"
if not exist build mkdir build
set "LOG=build\build_console.log"
rem one build at a time in this folder (port 2201): build\build.lock stays open for the whole build, so a second
rem build.bat can't open it and stops before touching anything (two at once undo each other's files). Windows
rem closes it when the build ends, even after a crash or a closed window, so it never needs deleting by hand.
set "RAN="
(call :locked %*) 9>"build\build.lock"
set "RC=%ERRORLEVEL%"
if not defined RAN (
  echo Another build is already running in this folder ^(build\build.lock is in use^). Wait for it to finish.
  if not "%NOPAUSE%"=="1" pause
  exit /b 1
)
findstr /c:"BUILD_FINISHED" "%LOG%" >nul && (echo Build finished: build\pc\sho.exe) || (echo Build FAILED: see %LOG%)
rem port 7400: the game disc. An .iso dropped on build.bat (or build.bat "D:\Games\Silent Hill Origins.iso") is checked
rem to be Silent Hill Origins (US, SLUS_217.31) and kept as iso= in build\pc\sho_pc.ini once the build is done. With no
rem .iso given and no disc kept yet, the Open dialog asks once (not with NOPAUSE=1: builds nobody watches never wait).
rem The build itself never needs the disc (port 5559; the game's icons come from the launcher's Import Icons, ports 7401/7404)
findstr /c:"BUILD_FINISHED" "%LOG%" >nul && call :disc7400 %1
if not "%NOPAUSE%"=="1" pause
exit /b %RC%

:locked
set "RAN=1"
echo sho-origins-native build started %DATE% %TIME%> "%LOG%"
call :main %*
exit /b %ERRORLEVEL%

:fail
echo %*
echo %*>> "%LOG%"
exit /b 1

:main
rem port 5556: the game is built from the hand-written code alone, so the ELF is no longer needed to build

if "%MSVC%"=="1" (
  echo [1/5] Checking tools ^(Visual Studio, cmake, ninja, git, Python^)
  echo === [1/5] tools: Visual Studio ^(MSVC=1^)>> "%LOG%"
  call :tools_msvc || exit /b 1
) else (
  echo [1/5] Checking tools ^(Clang, CMake, Ninja, git, Python: downloaded into .tools on the first run^)
  echo === [1/5] tools: llvm-mingw Clang>> "%LOG%"
  call :tools_clang || exit /b 1
)
"%PY%" -c "import sys" >nul 2>nul || (call :fail Python at "%PY%" does not run & exit /b 1)
echo python: %PY%>> "%LOG%"
rem port 5559 (12-04, no PS2Recomp left): the game is built from its hand-written code alone (decomp\, always built in),
rem with the function table from decomp\runtime (5554); there is no recompiled build any more (NORECOMP=0 is gone)
if "%NORECOMP%"=="0" (call :fail NORECOMP=0: the recompiled build is gone ^(port 5556^) & exit /b 1)
set "DECOMP=1"
set "OUT=%OUT%-sho"
set "SUF=%SUF%_sho"
set NORECOMPARGS=-DPS2X_NO_RECOMPILED=ON
rem port 6400 (12-03, requested: "Can we make the debuggers work through separate dlls so we can easily remove them for
rem release?"): the debug and test tools (F9 / F11 captures, the F1-F11 debug keys, fast-forward, replays, god mode,
rem traces, reports) are in build\pc\debug\sho_debug.dll, built with the game; sho.exe runs the same without it. set
rem DEBUG_TOOLS=0 first for a release build: the tools are compiled out of sho.exe, no DLL is made, and an old
rem build\pc\debug is moved (not deleted) to build\old_debug. Passed every time (cmake keeps options in its cache).
set DEBUGTOOLSARGS=-DPS2X_DEBUG_TOOLS=ON
if "%DEBUG_TOOLS%"=="0" set DEBUGTOOLSARGS=-DPS2X_DEBUG_TOOLS=OFF
if "%DEBUG_TOOLS%"=="0" (echo debug tools: off ^(release build^)& echo debug tools: off ^(release build^)>> "%LOG%") else (echo debug tools: on ^(debug\sho_debug.dll^)& echo debug tools: on ^(debug\sho_debug.dll^)>> "%LOG%")
rem port 6629 (12-04, requested: Tracy): set TRACY=1 first for a Tracy profiler build (-DPS2X_TRACY=ON: Tracy 0.13.1's
rem client goes into the exe). It builds in its own folder (%OUT%-tracy) to build\pc\sho_tracy.exe; sho.exe and
rem debug\sho_debug.dll are left as they are. Otherwise -DPS2X_TRACY=OFF, passed every time (cmake keeps options in its cache).
set "TRACYARGS=-DPS2X_TRACY=OFF"
set "GAMEEXE=sho.exe"
if "%TRACY%"=="1" (set "TRACYARGS=-DPS2X_TRACY=ON"& set "OUT=%OUT%-tracy"& set "SUF=%SUF%_tracy"& set "GAMEEXE=sho_tracy.exe")
if "%TRACY%"=="1" (echo Tracy profiler: on ^(build\pc\sho_tracy.exe; sho.exe left as it is^)& echo Tracy profiler: on ^(build\pc\sho_tracy.exe^)>> "%LOG%")
set STEP="%PY%" tools\run_step.py %LOG%

rem port 5556 (12-04): the runtime is built in .tools\runtime, made from the project's own runtime\ folder plus
rem base\patches and ports\ (tools\prepare.py runtime). Nothing is cloned or fetched. runtime\ is made once by
rem tools\vendor_runtime_5556.py; an old .tools\PS2Recomp is no longer used (left as it is).
set "P=.tools\runtime"
if not exist runtime\BASE_VERSION.txt (call :fail runtime\ is missing: run "%PY%" tools\vendor_runtime_5556.py once ^(port 5556^) & exit /b 1)
rem librw (aap/librw 18532c2) draws the game: .tools\librw, fetched once with git on the first build (as build.sh does,
rem port 6506). The game can't be built without it (port 6613).
set "LIBRW="
if exist ".tools\librw\rw.h" set "LIBRW=%CD%\.tools\librw"
if not defined LIBRW call :librw_fetch || exit /b 1
echo librw: %LIBRW%>> "%LOG%"
%STEP% 2/5 "Preparing the runtime (base + ports)" -- "%PY%" tools\prepare.py runtime "%P%" || exit /b 1
"%PY%" tools\prepare.py fixtimes decomp base tools >> "%LOG%" 2>&1
rem as old recomp.bat: no aggressive logs, unity batches of 8 game files (memory), ps2x_memgate (port 1009)
rem cmake only runs when %OUT% has no build.ninja yet or this script's cmake settings changed; otherwise ninja
rem re-runs it by itself when a CMakeLists.txt or a decomp file list changes
rem the hand-written game functions (decomp\src, 8,855 files compiled one by one, most of a full build) are left out
rem while build\pc\decomp.ini switches them all off ("use = none"); set DECOMP=1 to build them in anyway
set "DECOMPDIR=%CD%\decomp"
rem port 5559: the hand-written code is always built (there is no other game code), so decomp.ini can no longer turn it off
if not defined DECOMPDIR (echo hand-written functions: left out ^(decomp.ini: use = none^)& echo hand-written functions: left out ^(decomp.ini: use = none^)>> "%LOG%")
rem ports 6201 / 6202 (12-03): the hand-written functions build with ps2x_decomp.h precompiled and in unity batches
rem (decomp\README_BUILD.md); set DECOMP_PCH=0 or DECOMP_UNITY=0 first to turn one off. The unity scan lists the
rem files that must compile on their own (decomp\UNITY_SKIP.txt, rewritten only when it changes).
set "DECOMPPCH=ON"
if "%DECOMP_PCH%"=="0" set "DECOMPPCH=OFF"
rem GitHub copy: the decomp files are merged (tools\merge_decomp.py), so no unity batches by default
set "DECOMPUNITY=OFF"
if "%DECOMP_UNITY%"=="1" set "DECOMPUNITY=ON"
if defined DECOMPDIR if "%DECOMPUNITY%"=="ON" "%PY%" tools\decomp_unity_scan.py decomp >> "%LOG%" 2>&1
if defined DECOMPDIR (echo hand-written functions: precompiled header %DECOMPPCH%, unity batches %DECOMPUNITY%& echo hand-written functions: precompiled header %DECOMPPCH%, unity batches %DECOMPUNITY%>> "%LOG%")
rem port 5564 (12-04): sho.exe is a Windows-subsystem exe (no console at all, so FreeConsole never runs and the
rem CRT reopen of stdout/stderr closes no stale console handle values: the start-up CoreMessaging 0xE0464645).
rem set CONSOLE=1 first for the old console exe (debugging).
set "CONSOLEARGS=-DPS2X_SHOW_WINDOWS_CONSOLE=OFF"
if "%CONSOLE%"=="1" set "CONSOLEARGS=-DPS2X_SHOW_WINDOWS_CONSOLE=ON"
set CMAKEARGS=-S "%P%" -B %OUT% -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo %COMPILERARGS% ^
  -DPS2X_DECOMP_DIR="%DECOMPDIR%" -DPS2X_LIBRW_DIR="%LIBRW%" ^
  -DPS2X_ENABLE_AGRESSIVE_LOGS=OFF -DPS2X_RUNNER_UNITY_BUILD_BATCH_SIZE=8 -DPS2X_DECOMP_PCH=%DECOMPPCH% -DPS2X_DECOMP_UNITY=%DECOMPUNITY% %NORECOMPARGS% %DEBUGTOOLSARGS% %CONSOLEARGS% %TRACYARGS%
> build\cmake_args%SUF%.txt echo %CMAKEARGS%
if exist %OUT%\build.ninja "%PY%" tools\prepare.py stamp check build\cmake%SUF%.stamp build\cmake_args%SUF%.txt "%P%\.sho_clean_base" >nul 2>nul && (echo [3/5] Configuring   skipped, settings unchanged& echo [3/5] skipped: cmake settings unchanged>> "%LOG%"& goto cmake_done)
%STEP% 3/5 "Configuring (cmake)" -- cmake %CMAKEARGS% || exit /b 1
"%PY%" tools\prepare.py stamp write build\cmake%SUF%.stamp build\cmake_args%SUF%.txt "%P%\.sho_clean_base"
:cmake_done
rem ps2x_memgate (port 1009, old 0063) sits in front of every runtime and game-code compile, so it is built first
rem port 5559: nothing to recompile any more (the recompiler and its steps are gone): the build helper, then the game
%STEP% 4/5 "Building the build helper" -- ninja -C %OUT% ps2x_memgate || exit /b 1
%STEP% 5/5 "Building the game (sho.exe)" -- ninja -C %OUT% sho_game || exit /b 1
if not exist build\pc mkdir build\pc
set "EXE="
for /f "delims=" %%e in ('dir /s /b %OUT%\sho_game.exe 2^>nul') do set "EXE=%%e"
if not defined EXE (call :fail sho_game.exe not found under %OUT% & exit /b 1)
copy /y "%EXE%" build\pc\%GAMEEXE% >nul || (call :fail could not copy %GAMEEXE%: is the game still running? & exit /b 1)
rem port 7700: launcher.exe and psp_tool.exe copied from the build folder on every build, as sho.exe is. Their own
rem post-build copy (CMake) only runs when they are linked again, so a build\pc made fresh (deleted, or a copied or
rem cloned folder that kept .tools) got sho.exe but no launcher.exe or psp_tool.exe
rem port 7920: psp_tool.exe goes to build\pc\tools, with tools\import_psp.bat and tools\psp_check.bat (from the
rem   runtime's core\src\launcher\tools, written with Windows line endings): Import PSP Files and the launcher's Play
rem   check use only those, so build\pc works on its own. An old build\pc\psp_tool.exe is moved (not deleted) to
rem   build\old_tools\<number>, so nothing finds a stale copy
if not "%TRACY%"=="1" for /f "delims=" %%e in ('dir /s /b %OUT%\launcher.exe 2^>nul') do copy /y "%%e" build\pc\launcher.exe >nul || echo   could not copy launcher.exe ^(is it running?^)
if not "%TRACY%"=="1" if not exist build\pc\tools mkdir build\pc\tools
if not "%TRACY%"=="1" for /f "delims=" %%e in ('dir /s /b %OUT%\psp_tool.exe 2^>nul') do copy /y "%%e" build\pc\tools\psp_tool.exe >nul || echo   could not copy tools\psp_tool.exe ^(is it running?^)
if not "%TRACY%"=="1" for %%b in (import_psp psp_check) do "%PY%" -c "import os, sys; d = open(sys.argv[1], 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'); o = sys.argv[2]; os.path.isfile(o) and open(o, 'rb').read() == d or open(o, 'wb').write(d)" "%P%\core\src\launcher\tools\%%b.bat" build\pc\tools\%%b.bat || echo   could not copy tools\%%b.bat
set "OLDTOOLS=build\old_tools\%RANDOM%%RANDOM%"
if exist build\pc\psp_tool.exe (
  echo   moving the old build\pc\psp_tool.exe to %OLDTOOLS% ^(psp_tool.exe is in build\pc\tools now^) ...
  mkdir "%OLDTOOLS%"
  move /y build\pc\psp_tool.exe "%OLDTOOLS%\" >> "%LOG%" 2>&1
)
rem port 6400: a release build (DEBUG_TOOLS=0) leaves no debug tools beside the game: an old build\pc\debug goes to
rem build\old_debug\<number> (moved, never deleted or written over)
if "%DEBUG_TOOLS%"=="0" if exist build\pc\debug\* (
  echo   moving the old debug tools out of build\pc to build\old_debug ...
  set "OLDDEBUG=build\old_debug\%RANDOM%%RANDOM%"
  call mkdir "%%OLDDEBUG%%"
  call move /y build\pc\debug\* "%%OLDDEBUG%%" >> "%LOG%" 2>&1
  rd build\pc\debug >> "%LOG%" 2>&1
)
rem port 6400: with the tools on, debug\sho_debug.dll as built (its own post-build step copies it too; this also
rem puts it back after a release build moved it, when nothing needed relinking)
if not "%DEBUG_TOOLS%"=="0" if not "%TRACY%"=="1" for /f "delims=" %%d in ('dir /s /b %OUT%\sho_debug.dll 2^>nul') do (
  if not exist build\pc\debug mkdir build\pc\debug
  copy /y "%%d" build\pc\debug\sho_debug.dll >nul || echo   could not copy debug\sho_debug.dll ^(is the game running?^)
)
rem DLLs the exe needs, if any (MSVC=1 DLL builds: FFmpeg's, copied next to it by the runtime's post-build step)
for %%e in ("%EXE%") do set "EXEDIR=%%~dpe"
if "%MSVC%"=="1" if exist "%EXEDIR%*.dll" xcopy /d /y /q "%EXEDIR%*.dll" build\pc\ >nul
rem port 3900: the Clang build links everything into sho.exe, launcher.exe and psp_tool.exe (port 2200: -static), so
rem   the game folder needs no DLLs. DLLs left in build\pc by an old MSVC=1 build, and its sho_msvc_backup.exe, are
rem   moved (not deleted) to build\old_msvc, where that old exe still runs. Then each exe's DLL list is checked:
rem   tools\check_exe_dlls.py says if one needs a DLL that is not part of Windows (it never fails the build)
if not "%MSVC%"=="1" (
  if exist build\pc\*.dll (
    echo   moving the old Visual Studio build's DLLs out of build\pc to build\old_msvc ...
    if not exist build\old_msvc mkdir build\old_msvc
    move /y build\pc\*.dll build\old_msvc\ >> "%LOG%" 2>&1
    if exist build\pc\sho_msvc_backup.exe move /y build\pc\sho_msvc_backup.exe build\old_msvc\ >> "%LOG%" 2>&1
  )
  echo === DLL check ^(tools\check_exe_dlls.py^)>> "%LOG%"
  rem port 6400: the top of build\pc must still have no DLLs; debug\sho_debug.dll may need only Windows' own
  "%PY%" tools\check_exe_dlls.py --folder build\pc build\pc\%GAMEEXE% build\pc\launcher.exe build\pc\tools\psp_tool.exe build\pc\debug\sho_debug.dll > build\dll_check.txt 2>&1
  type build\dll_check.txt
  type build\dll_check.txt>> "%LOG%"
)
rem port 7401: the icons imported with the launcher's Import Icons (build\pc\icons\) put back into the freshly built
rem exes; nothing happens when none were imported (the exes are built without the game's icons)
if exist build\pc\icons\sho.ico if exist build\pc\tools\psp_tool.exe build\pc\tools\psp_tool.exe --apply-icons >> "%LOG%" 2>&1 || echo   the imported icons could not be put back: see %LOG%
rem port 2205: sign sho.exe and launcher.exe with this PC's own self-signed code-signing certificate (made once, private
rem key kept in Windows' certificate store, never in this folder): tools\sign_exes.ps1. Not signing never fails the build.
rem set SIGN=0 to skip it
rem port 3500: psp_tool.exe (built next to launcher.exe) is signed too (port 7920: build\pc\tools\psp_tool.exe)
set "PSPTOOL_SIGN="
if exist build\pc\tools\psp_tool.exe set "PSPTOOL_SIGN=build\pc\tools\psp_tool.exe"
rem port 6400: the debug tools DLL too, when there is one
set "DEBUGDLL_SIGN="
if exist build\pc\debug\sho_debug.dll set "DEBUGDLL_SIGN=build\pc\debug\sho_debug.dll"
if not "%SIGN%"=="0" (
  echo   signing sho.exe, launcher.exe and psp_tool.exe ...
  echo === signing ^(tools\sign_exes.ps1^)>> "%LOG%"
  powershell -NoProfile -ExecutionPolicy Bypass -File tools\sign_exes.ps1 build\pc\%GAMEEXE% build\pc\launcher.exe %PSPTOOL_SIGN% %DEBUGDLL_SIGN% >> "%LOG%" 2>&1 || echo   signing did not work ^(the game is fine^): see %LOG%
)
echo compiler: %COMPILERNAME%>> "%LOG%"
echo BUILD_FINISHED>> "%LOG%"
rem port 2206: once per project folder, after the build is done, Windows asks whether to trust this PC's build
rem certificate (tools\trust_signing_cert.ps1: Yes = signature shows as valid). Not asked again after Yes or No
rem (build\signing_trust_asked.txt); tools\trust_signing_cert.bat asks again. set TRUST=0 to skip it
if not "%SIGN%"=="0" if not "%TRUST%"=="0" if not exist build\signing_trust_asked.txt (
  echo   Windows will ask once whether to trust this PC's build certificate: answer Yes ^(TRUST=0 skips^) ...
  echo === trusting the signing certificate ^(tools\trust_signing_cert.ps1^)>> "%LOG%"
  powershell -NoProfile -ExecutionPolicy Bypass -File tools\trust_signing_cert.ps1 >> "%LOG%" 2>&1
  if not errorlevel 1 echo asked> build\signing_trust_asked.txt
  if errorlevel 2 echo asked> build\signing_trust_asked.txt
)
exit /b 0

rem ---------------------------------------------------------------------------------------------------------------
rem librw 18532c2 into .tools\librw with git (a fresh folder has none). Windows line endings, as git for Windows
rem checks it out, so the build's librw changes (core\cmake\LibrwGl3.cmake) find their text
:librw_fetch
echo   fetching librw 18532c2 with git ...
echo fetching librw 18532c2>> "%LOG%"
if exist .tools\librw.tmp rd /s /q .tools\librw.tmp
git init -q .tools\librw.tmp >> "%LOG%" 2>&1 || (call :fail could not fetch librw ^(git init^) & exit /b 1)
git -C .tools\librw.tmp fetch -q --depth 1 https://github.com/aap/librw 18532c2e13efbc1aa43f0b00b4459831f9414de0 >> "%LOG%" 2>&1 || (call :fail could not fetch librw ^(git, internet connection?^) & exit /b 1)
git -C .tools\librw.tmp -c core.autocrlf=true -c advice.detachedHead=false checkout -q FETCH_HEAD >> "%LOG%" 2>&1 || (call :fail could not check out librw & exit /b 1)
if not exist .tools\librw.tmp\rw.h (call :fail librw was fetched but rw.h is missing & exit /b 1)
move .tools\librw.tmp .tools\librw >nul || (call :fail could not move .tools\librw.tmp to .tools\librw & exit /b 1)
set "LIBRW=%CD%\.tools\librw"
exit /b 0
rem ---------------------------------------------------------------------------------------------------------------
rem port 7400: the disc after a build (see above). sho.exe --set-disc / --find-disc check, ask and keep it, then quit
:disc7400
if not exist build\pc\sho.exe exit /b 0
if "%~1"=="" goto disc7400_find
if /i "%~x1"==".iso" goto disc7400_set
if /i "%~x1"==".bin" goto disc7400_set
exit /b 0
:disc7400_set
echo   checking the disc %~nx1 ...
start "" /wait build\pc\sho.exe --set-disc "%~f1"
if errorlevel 1 goto disc7400_wrong
echo   Game disc kept: %~f1
exit /b 0
:disc7400_wrong
echo   That file isn't the Silent Hill Origins ^(US^) disc, so the disc wasn't changed.
exit /b 0
:disc7400_find
if "%NOPAUSE%"=="1" exit /b 0
start "" /wait build\pc\sho.exe --find-disc
if errorlevel 1 goto disc7400_none
echo   Game disc: OK ^(play.bat starts the game; drop another .iso on play.bat to change it^)
exit /b 0
:disc7400_none
echo   No game disc yet: drop your Silent Hill Origins ^(US^) .iso on play.bat.
exit /b 0

rem ---------------------------------------------------------------------------------------------------------------
rem Clang from llvm-mingw (default, port 2200): everything downloaded into .tools on the first run, nothing installed
:tools_clang
set "LLVM=%CD%\.tools\llvm-mingw-20261117-ucrt-x86_64"
set "CMAKEDIR=%CD%\.tools\cmake-3.31.12-windows-x86_64"
set "NINJADIR=%CD%\.tools\ninja-1.13.2"
set "GITDIR=%CD%\.tools\mingit-2.56.1"
call :fetch "llvm-mingw (Clang, 190 MB)" https://github.com/mstorsjo/llvm-mingw/releases/download/20261117/llvm-mingw-20261117-ucrt-x86_64.zip 4d002e330a0f703625aa5ccbc37e96f8f824413e163bfc7336774aabd2c3a412 "%LLVM%" llvm-mingw-20261117-ucrt-x86_64 bin\clang++.exe || exit /b 1
call :fetch "CMake (45 MB)" https://github.com/Kitware/CMake/releases/download/v3.31.12/cmake-3.31.12-windows-x86_64.zip 0c4baa40f28b3f8225eb3fdf6946c987b4fe901403b4eaf2fbbd9378100aaa0c "%CMAKEDIR%" cmake-3.31.12-windows-x86_64 bin\cmake.exe || exit /b 1
call :fetch "Ninja (1 MB)" https://github.com/ninja-build/ninja/releases/download/v1.13.2/ninja-win.zip 07fc8261b42b20e71d1720b39068c2e14ffcee6396b76fb7a795fb460b78dc65 "%NINJADIR%" . ninja.exe || exit /b 1
rem port 3401's download of a Python for the PSP tools is gone (port 3500): they are build\pc\psp_tool.exe now,
rem   built with the game, so Import PSP Files and the launcher's Play need no Python
rem our tools first; llvm-mingw's busybox (sh, sed, awk... for FFmpeg's configure script) last, so it never stands in
rem for Windows' own find/sort/tar
set "PATH=%LLVM%\bin;%CMAKEDIR%\bin;%NINJADIR%;%PATH%;%LLVM%\busybox\bin"
where git >nul 2>nul && goto clang_have_git
if exist "%GITDIR%\cmd\git.exe" goto clang_mingit
call :fetch "MinGit (git, 40 MB; git is not installed)" https://github.com/git-for-windows/git/releases/download/v2.56.1.windows.1/MinGit-2.56.1-64-bit.zip 4a92850b6e917da4fd010669b614b55dccf5b0ec333a534cc4be4700dfefdafd "%GITDIR%" . cmd\git.exe || exit /b 1
:clang_mingit
set "PATH=%GITDIR%\cmd;%PATH%"
:clang_have_git
for %%t in (clang++ cmake ninja git mingw32-make sh) do (where %%t >nul 2>nul || (call :fail %%t not found after the downloads into .tools & exit /b 1))
rem Python: llvm-mingw's own (3.14), unless PY is set
if not defined PY set "PY=%LLVM%\python\bin\python3.exe"
set "OUT=.tools\out-clang"
set "SUF=_clang"
set "COMPILERNAME=llvm-mingw 20261117 Clang"
rem -ffile-prefix-map: source paths baked into the program (__FILE__, asserts) start at "." instead of this folder,
rem so a build carries no user or folder names (left out when the folder's path has a space: compiler flags are split there)
set "SRCMAP=%CD:\=/%"
set "PREFIXMAP="
if "%CD: =%"=="%CD%" set "PREFIXMAP= -ffile-prefix-map=%SRCMAP%=."
set COMPILERARGS=-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ ^
  "-DCMAKE_CXX_FLAGS_RELWITHDEBINFO=-O2 -DNDEBUG%PREFIXMAP%" "-DCMAKE_C_FLAGS_RELWITHDEBINFO=-O2 -DNDEBUG%PREFIXMAP%"
clang++ --version >> "%LOG%" 2>&1
cmake --version >> "%LOG%" 2>&1
exit /b 0

rem :fetch "what" URL SHA256 FINALDIR TOPDIR CHECKFILE   download a zip once into FINALDIR (TOPDIR = the zip's own top
rem folder, or . when the files sit at its top), checked against its SHA-256; skipped when FINALDIR\CHECKFILE exists
:fetch
if exist "%~4\%~6" exit /b 0
echo   downloading %~1 ...
echo downloading %~2>> "%LOG%"
if not exist .tools\dl mkdir .tools\dl
set "ZIP=.tools\dl\%~nx4.zip"
"%SystemRoot%\System32\curl.exe" -L --fail --retry 3 -o "%ZIP%" "%~2" >> "%LOG%" 2>&1 || (call :fail download failed: %~2 ^(internet connection?^) & exit /b 1)
"%SystemRoot%\System32\certutil.exe" -hashfile "%ZIP%" SHA256 | findstr /i /c:"%~3" >nul || (del "%ZIP%" & call :fail %ZIP%: SHA-256 is not the expected one, download deleted ^(try again^) & exit /b 1)
echo   unpacking %ZIP% ...
if exist .tools\_unpack rd /s /q .tools\_unpack
mkdir .tools\_unpack
"%SystemRoot%\System32\tar.exe" -xf "%ZIP%" -C .tools\_unpack >> "%LOG%" 2>&1 || (call :fail could not unpack %ZIP% & exit /b 1)
if exist "%~4" rd /s /q "%~4"
if "%~5"=="." (move .tools\_unpack "%~4" >nul) else (move ".tools\_unpack\%~5" "%~4" >nul & rd /s /q .tools\_unpack)
if not exist "%~4\%~6" (call :fail %ZIP% unpacked but %~6 is missing & exit /b 1)
del "%ZIP%"
exit /b 0

rem ---------------------------------------------------------------------------------------------------------------
rem MSVC=1: Visual Studio as before 2200 (cl, VS's cmake and ninja, .tools\out)
:tools_msvc
where cl >nul 2>nul && goto have_vs
set "VS="
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not exist "%VS%\VC\Auxiliary\Build\vcvars64.bat" (call :fail Visual Studio with C++ not found ^(leave MSVC unset to build with the downloaded Clang^) & exit /b 1)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >> "%LOG%" 2>&1
where cl >nul 2>nul || (call :fail Visual Studio setup failed: cl.exe not found after vcvars64.bat & exit /b 1)
:have_vs
where cmake >nul 2>nul || (call :fail cmake not found: install "C++ CMake tools for Windows" in the Visual Studio Installer & exit /b 1)
where ninja >nul 2>nul || (call :fail ninja not found: install "C++ CMake tools for Windows" in the Visual Studio Installer & exit /b 1)
where git >nul 2>nul || (call :fail git not found: install it from https://git-scm.com/ & exit /b 1)
rem Python: PY if set, .tools\venv here, llvm-mingw's (once a Clang build downloaded it),
rem py -3, python on PATH
if not defined PY if exist ".tools\venv\Scripts\python.exe" set "PY=%CD%\.tools\venv\Scripts\python.exe"
if not defined PY if exist ".tools\llvm-mingw-20261117-ucrt-x86_64\python\bin\python3.exe" set "PY=%CD%\.tools\llvm-mingw-20261117-ucrt-x86_64\python\bin\python3.exe"
if not defined PY (py -3 -c "import sys" >nul 2>nul && for /f "delims=" %%p in ('py -3 -c "import sys; print(sys.executable)"') do set "PY=%%p")
if not defined PY (python -c "import sys" >nul 2>nul && for /f "delims=" %%p in ('python -c "import sys; print(sys.executable)"') do set "PY=%%p")
if not defined PY (call :fail Python 3 not found: install it from https://www.python.org/ & exit /b 1)
set "OUT=.tools\out"
set "SUF="
set "COMPILERNAME=Visual Studio cl"
set COMPILERARGS=-DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl ^
  "-DCMAKE_CXX_FLAGS_RELWITHDEBINFO=/O2 /Ob1 /DNDEBUG /bigobj" "-DCMAKE_C_FLAGS_RELWITHDEBINFO=/O2 /Ob1 /DNDEBUG" -DCMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO=/INCREMENTAL:NO
exit /b 0
