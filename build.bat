@echo off
for /F %%a in ('echo prompt $E ^| cmd') do set "ESC=%%a"
setlocal enabledelayedexpansion

set "SOURCES="
for /r "./src" %%f in (*.c) do (
    set "SOURCES=!SOURCES! "%%f""
)

if /i "%1"=="debug" (
    echo %ESC%[1;36m[DEBUG MODE]%ESC%[0m
    mkdir debug 2>nul
    gcc -gdwarf -g3 -Og -I./src -I./lib -DPCRE2_CODE_UNIT_WIDTH=8 !SOURCES! ./lib/md4c.c ./lib/pcre2.c -o debug/mmdth_debug.exe
) else (
    echo %ESC%[1;35m[RELEASE MODE]%ESC%[0m
    gcc -O3 -march=native -I./src -I./lib -DPCRE2_CODE_UNIT_WIDTH=8 !SOURCES! ./lib/md4c.c ./lib/pcre2.c -o mmdth.exe
)

if %errorlevel% neq 0 (
    echo %ESC%[1;31mBUILD FAILED%ESC%[0m with error %errorlevel%
) else (
    echo %ESC%[1;32mBUILD SUCCESSFUL%ESC%[0m
)
