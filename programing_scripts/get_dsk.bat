@echo off
setlocal enabledelayedexpansion

if "%~1"=="" (
    echo Error. please insert j-link ID
    exit /b 1
)

call get_hex_dsk.bat %~1

set "hexString="
for /f "delims=" %%i in (result.txt) do set "hexString=%%i"

call hex_to_dsk.bat !hexString!

del result.txt

endlocal