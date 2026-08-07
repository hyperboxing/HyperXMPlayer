@echo off
setlocal
cd /d "%~dp0"

if exist "HyperXMPlayer.exe" del /q "HyperXMPlayer.exe"
if exist "HyperXMPlayer.res" del /q "HyperXMPlayer.res"
if exist "HyperXMPlayer.exe" goto :clean_failed
if exist "HyperXMPlayer.res" goto :clean_failed

"C:\winprog\C\bin\windres.exe" "HyperXMPlayer.rc" -O coff -o "HyperXMPlayer.res"
if errorlevel 1 goto :resource_failed

"C:\winprog\C\bin\gcc.exe" -B"C:\winprog\C\bin" -std=c11 -O2 -Wall -Wextra -Wpedantic -ffunction-sections -fdata-sections -DHYPERXMPLAYER_STANDALONE -municode -mwindows "HyperXMPlayer.c" "FT2-Clone-Sources\src\ft2_replayer.c" "FT2-Clone-Sources\src\ft2_tables.c" "FT2-Clone-Sources\src\mixer\ft2_mix.c" "FT2-Clone-Sources\src\mixer\ft2_silence_mix.c" "FT2-Clone-Sources\src\gfxdata\ft2_bmp_fonts.c" "HyperXMPlayer.res" -Wl,--gc-sections -o "HyperXMPlayer.exe" -luser32 -lgdi32 -lcomdlg32 -lshell32 -lwinmm -lole32 -lgdiplus -lm
if errorlevel 1 goto :compile_failed

if not exist "HyperXMPlayer.exe" goto :missing_output
del /q "HyperXMPlayer.res"
if exist "HyperXMPlayer.res" goto :intermediate_cleanup_failed
echo Build succeeded: HyperXMPlayer.exe
exit /b 0

:clean_failed
echo Build failed: stale output could not be removed.
exit /b 1

:resource_failed
echo Build failed: resource compilation error.
exit /b 1

:compile_failed
echo Build failed: C compilation or link error.
exit /b 1

:missing_output
echo Build failed: linker returned success but HyperXMPlayer.exe is missing.
exit /b 1

:intermediate_cleanup_failed
echo Build failed: intermediate resource output could not be removed.
exit /b 1
