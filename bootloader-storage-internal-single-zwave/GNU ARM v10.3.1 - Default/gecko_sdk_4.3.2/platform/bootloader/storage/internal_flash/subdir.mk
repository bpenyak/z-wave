################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.c 

OBJS += \
./gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.o 

C_DEPS += \
./gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.d 


# Each subdirectory must supply rules for building sources it contributes
gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.o: ../gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.c gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU ARM C Compiler'
	arm-none-eabi-gcc -g -gdwarf-2 -mcpu=cortex-m4 -mthumb -std=c99 '-DZGM130S037HGN=1' '-DPARSER_HAS_APPLICATION_UPGRADE_VALIDATION_CALLBACK=1' '-DBOOTLOADER_ENABLE=1' '-DBOOTLOADER_SECOND_STAGE=1' '-DSL_RAMFUNC_DISABLE=1' '-D__START=main' '-D__STARTUP_CLEAR_BSS=1' '-DBTL_PARSER_SUPPORT_CUSTOM_TAGS=1' '-DBTL_PARSER_SUPPORT_LZ4=1' '-DBOOTLOADER_SUPPORT_INTERNAL_STORAGE=1' '-DBOOTLOADER_SUPPORT_STORAGE=1' '-DSL_BOARD_NAME="BRD4207A"' '-DSL_BOARD_REV="A00"' '-DHARDWARE_BOARD_DEFAULT_RF_BAND_868=1' '-DHARDWARE_BOARD_SUPPORTS_3_RF_BANDS=1' '-DHARDWARE_BOARD_SUPPORTS_RF_BAND_868=1' '-DHARDWARE_BOARD_SUPPORTS_RF_BAND_914=1' '-DHARDWARE_BOARD_SUPPORTS_RF_BAND_924=1' '-DSL_COMPONENT_CATALOG_PRESENT=1' '-DMBEDTLS_CONFIG_FILE=<sl_mbedtls_config.h>' '-DMBEDTLS_PSA_CRYPTO_CLIENT=1' '-DMBEDTLS_PSA_CRYPTO_CONFIG_FILE=<psa_crypto_config.h>' -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\config" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\autogen" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\Device\SiliconLabs\ZGM13\Include" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\debug" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\parser\compression" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\parser" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\api" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\core\flash" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\bootloader\security" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\CMSIS\Core\Include" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\emlib\inc" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\common\inc" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\security\sl_component\sl_mbedtls_support\config" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\security\sl_component\sl_mbedtls_support\inc" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\util\third_party\mbedtls\include" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\util\third_party\mbedtls\library" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\security\sl_component\sl_psa_driver\inc" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\util\silicon_labs\silabs_core\memory_manager" -I"D:\TLJ\z_wave_ota_test\OTA_ZGM130S\bootloader-storage-internal-single-zwave\gecko_sdk_4.3.2\platform\common\toolchain\inc" -Os -Wall -Wextra -ffunction-sections -fdata-sections -imacrossl_gcc_preinclude.h -mfpu=fpv4-sp-d16 -mfloat-abi=softfp --specs=nano.specs -c -fmessage-length=0 -MMD -MP -MF"gecko_sdk_4.3.2/platform/bootloader/storage/internal_flash/btl_storage_internal_flash.d" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


