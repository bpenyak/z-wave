@echo off
setlocal enabledelayedexpansion

if "%~1"=="" (
    echo Error. please insert j-link ID
    exit /b 1
)

commander.exe --apack device lock --debug disable --serialno %~1 --tif swd -d zgm130s037hgn

commander.exe --apack device protect --write --disable --serialno %~1 --tif swd -d zgm130s037hgn

commander.exe --apack device masserase --serialno %~1 --tif swd -d zgm130s037hgn

echo Clear freq region. Waiting!

commander.exe --apack flash --serialno %~1 --tokengroup znet --token MFG_ZWAVE_COUNTRY_FREQ:0xFF -d zgm130s037hgn

timeout /t 2 /nobreak

commander.exe --apack flash --serialno %~1 --tif swd --address 0x0 -d zgm130s037hgn bootloader.hex

commander.exe --apack flash --serialno %~1 --tif swd --address 0x0 -d zgm130s037hgn application.hex

echo HW reset. Waiting!

timeout /t 3 /nobreak

call get_dsk.bat %~1

commander.exe --apack device zwave-qrcode --serialno %~1 --timeout 2000 --tif swd -d zgm130s037hgn

endlocal