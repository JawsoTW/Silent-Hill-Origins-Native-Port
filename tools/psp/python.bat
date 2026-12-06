@echo off
rem port 3010: sets PY to a Python for the PSP tools, the same places build.bat looks (its llvm-mingw Python first)
rem port 3300: a Python is used only when it has what the PSP tools import (zlib, json, struct). The llvm-mingw
rem   Python build.bat fetches has no zlib, so every PSP tool stopped at its first line and play.bat / the
rem   launcher's Play never rebuilt the PSP geometry pak (PSP ROOMS / CHARACTER MODELS / TEXTURES ... never showed).
rem port 3400: nothing to install. When no Python with zlib is found, the python.org embeddable Python 3.12.10
rem   (it has zlib built in) is downloaded once into .tools\python-3.12.10-embed-amd64, SHA-256 checked, with the
rem   curl.exe, certutil and tar.exe that come with Windows 10 / 11 (as build.bat does for its tools).
set "PY="
set "PYEMB_VER=3.12.10"
set "PYEMB_SHA=4acbed6dd1c744b0376e3b1cf57ce906f9dc9e95e68824584c8099a63025a3c3"
for %%r in ("%~dp0..\..") do set "PYEMB_ROOT=%%~fr"
set "PYEMB_DIR=%PYEMB_ROOT%\.tools\python-%PYEMB_VER%-embed-amd64"
call :try "%~dp0..\..\.tools\llvm-mingw-20261117-ucrt-x86_64\python\bin\python3.exe"
if not defined PY call :try "%PYEMB_DIR%\python.exe"
if not defined PY call :try "%~dp0..\..\.tools\venv\Scripts\python.exe"
if not defined PY for /f "delims=" %%p in ('py -3 -c "import zlib, json, struct, sys; print(sys.executable)" 2^>nul') do set "PY=%%p"
if not defined PY for /f "delims=" %%p in ('python -c "import zlib, json, struct, sys; print(sys.executable)" 2^>nul') do set "PY=%%p"
if not defined PY call :fetch
if not defined PY call :try "%PYEMB_DIR%\python.exe"
if not defined PY (echo [psp] no Python with zlib, and the download of Python %PYEMB_VER% into .tools did not work: check the internet connection and try again & exit /b 1)
exit /b 0

:try
if not exist "%~1" exit /b 0
"%~f1" -c "import zlib, json, struct" >nul 2>nul && set "PY=%~f1"
exit /b 0

:fetch
echo [psp] getting Python %PYEMB_VER% for the PSP tools (once, about 11 MB, into .tools)
if not exist "%PYEMB_ROOT%\.tools\dl" mkdir "%PYEMB_ROOT%\.tools\dl" >nul 2>nul
set "PYEMB_ZIP=%PYEMB_ROOT%\.tools\dl\python-%PYEMB_VER%-embed-amd64.zip"
if not exist "%PYEMB_ZIP%" "%SystemRoot%\System32\curl.exe" -sSL --fail --retry 3 -o "%PYEMB_ZIP%" "https://www.python.org/ftp/python/%PYEMB_VER%/python-%PYEMB_VER%-embed-amd64.zip" || (echo [psp] Python download failed ^(internet connection?^) & del "%PYEMB_ZIP%" >nul 2>nul & exit /b 0)
"%SystemRoot%\System32\certutil.exe" -hashfile "%PYEMB_ZIP%" SHA256 | findstr /i /c:"%PYEMB_SHA%" >nul || (echo [psp] the Python download has the wrong SHA-256: deleted, not used & del "%PYEMB_ZIP%" >nul 2>nul & exit /b 0)
if not exist "%PYEMB_DIR%" mkdir "%PYEMB_DIR%" >nul 2>nul
"%SystemRoot%\System32\tar.exe" -xf "%PYEMB_ZIP%" -C "%PYEMB_DIR%" || (echo [psp] could not unpack the Python download & exit /b 0)
echo [psp] Python %PYEMB_VER% is in .tools\python-%PYEMB_VER%-embed-amd64
exit /b 0
