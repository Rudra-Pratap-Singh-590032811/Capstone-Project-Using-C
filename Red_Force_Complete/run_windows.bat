@echo off
cd /d "%~dp0"
where gcc >nul 2>&1
if errorlevel 1 (
 echo GCC not found. Install MSYS2 MinGW-w64 GCC and add it to PATH.
 pause
 exit /b 1
)
gcc -std=c11 -Wall -Wextra -O2 main.c bus.c reservation.c utilities.c file_handler.c reports.c dashboard.c -o red_force_bus.exe
if errorlevel 1 (echo Compilation failed. & pause & exit /b 1)
red_force_bus.exe
pause
