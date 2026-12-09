@echo off
chcp 65001 >nul

rem Build the project with gcc. Keep this file ASCII-only: cmd.exe misparses
rem multi-byte characters inside batch blocks and can hang.
rem cc1.exe needs the MinGW bin directory on PATH, otherwise gcc exits with
rem code 1 without printing anything (STATUS_DLL_NOT_FOUND).

set GCC=gcc
if exist "C:\MinGW\bin\gcc.exe" set GCC=C:\MinGW\bin\gcc.exe
if exist "C:\MinGW\bin\gcc.exe" set PATH=C:\MinGW\bin;%PATH%

"%GCC%" -std=c99 -Wall -Wextra -g -o app.exe src\main.c src\menu.c src\list.c src\file_io.c src\features.c src\util.c
if errorlevel 1 goto fail

echo.
echo Build OK: app.exe
exit /b 0

:fail
echo.
echo Build FAILED - read the first error message above.
exit /b 1
