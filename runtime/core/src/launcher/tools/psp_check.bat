@echo off
rem port 7920: the launcher's Play check from the game folder alone (build\pc; was the project's tools\psp\run.bat
rem   --quick): psp_tool.exe in this tools folder makes the PSP data file (gamedata\psp\SH_psp_v2.pak) when it is
rem   missing or out of date, else it ends at once. No Python, no PowerShell.
rem   tools\psp_check.bat               the same as tools\psp_check.bat --quick
rem   tools\psp_check.bat --check       only says whether it is up to date (exit 3: it needs building)
rem   Exit 9: psp_tool.exe isn't here (run build.bat).
setlocal
cd /d "%~dp0"
if exist "%~dp0psp_tool.exe" goto have_tool
echo psp_tool.exe isn't in %~dp0: run build.bat once first.
exit /b 9
:have_tool
for %%p in ("%~dp0..") do set "PC=%%~fp"
set "ARGS=%*"
if not defined ARGS set "ARGS=--quick"
"%~dp0psp_tool.exe" --pc "%PC%" %ARGS%
exit /b %ERRORLEVEL%
