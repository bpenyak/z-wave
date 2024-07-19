@echo off
setlocal enabledelayedexpansion

rem check argument
if "%~1"=="" (
    echo please? insert hex digits
    exit /b 1
)

rem get result
set "hex_values=%*"

rem init variables
set "combined_hex="
set "decimal_values="

rem merging couples of digits
for %%a in (%hex_values%) do (
    if defined combined_hex (
        set "combined_hex=!combined_hex!%%a"
        set /a "decimal_value=0x!combined_hex!"
        set "formatted_value=00000!decimal_value!"
        set "formatted_value=!formatted_value:~-5!"
        if defined decimal_values (
            set "decimal_values=!decimal_values!-!formatted_value!"
        ) else (
            set "decimal_values=!formatted_value!"
        )
        set "combined_hex="
    ) else (
        set "combined_hex=%%a"
    )
)
rem displaying results
echo DSK key: %decimal_values%

endlocal