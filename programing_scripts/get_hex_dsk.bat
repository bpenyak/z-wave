@echo off
setlocal enabledelayedexpansion

if "%~1"=="" (
    echo Error. please insert j-link ID
    exit /b 1
)

commander readmem --range 0x0FE043CC:+16 --device ZGM130S --serialno %~1 | python3 parse.py > result.txt

endlocal