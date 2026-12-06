@echo off
rem port 3010: tools\psp\psp_import.py with a Python found as build.bat finds one (for launcher.exe's Play:
rem   run.bat --check, then run.bat --quick when the PSP geometry pak doesn't match the settings). Exit 9: no Python.
rem port 3500: build\pc\psp_tool.exe (the same arguments, no Python); the Python tools only while it isn't built yet
if not exist "%~dp0..\..\build\pc\psp_tool.exe" goto python
"%~dp0..\..\build\pc\psp_tool.exe" %*
exit /b %ERRORLEVEL%
:python
call "%~dp0python.bat" || (echo No Python found: run build.bat once first. & exit /b 9)
"%PY%" -u "%~dp0psp_import.py" %*
exit /b %ERRORLEVEL%
