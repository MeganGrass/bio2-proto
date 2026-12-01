@echo off
rem build.bat - runs make in the project folder, passing its arguments on (e.g. "build.bat rebuild"), and reports
rem a failure. Run setup.bat once before the first build.
cd /d "%~dp0"
make %*
if errorlevel 1 (
    echo.
    echo BUILD FAILED - see above for details.
    exit /b 1
)
echo.
echo built OBJ\PSX
