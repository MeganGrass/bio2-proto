@echo off
rem setup.bat - prepares the build, once:
rem   1. builds GCC 2.6.3 into tools\gcc-2.6.3-psx (tools\build_gcc.bat: needs an internet connection, git and
rem      MSYS2; skipped when cc1.exe is already there),
rem   2. builds the custom PSY-Q libraries this project needs into tools\custom-sdk ("make sdklib": copies of the
rem      libraries it changes, whose members PSY-Q 3.5's PSYLIB moves or removes under DOSBox, with no window,
rem      and the stub object that the link needs beside them).
rem Run this before compiling for the first time, and again whenever tools\sdk_order.txt or tools\sdkroot.ini
rem changes. "make" alone never rebuilds either one -- it only reads what setup.bat already put there.
rem
rem Before running this, edit tools\sdkroot.ini to point at your own PSY-Q SDK installs and DOSBox.
cd /d "%~dp0"
if not exist OBJ\PSX mkdir OBJ\PSX
call tools\build_gcc.bat
if errorlevel 1 goto failed
make sdklib
if errorlevel 1 goto failed
echo.
echo built the custom PSY-Q libraries, located in tools\custom-sdk
exit /b 0

:failed
echo.
echo SETUP FAILED - see above for details.
exit /b 1
