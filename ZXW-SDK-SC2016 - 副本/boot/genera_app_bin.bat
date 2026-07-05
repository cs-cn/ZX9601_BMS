@echo off
set INPUT_BIN=%~1
set "OUTPUT_BIN=%~dpn1_with_bootloader%~x1"
@REM echo %INPUT_BIN%
@REM echo %OUTPUT_BIN%
py ../../../boot/genera_app_bin.py ../../../boot/sc20xx_boot_startup.bin "%INPUT_BIN%" "%OUTPUT_BIN%"
