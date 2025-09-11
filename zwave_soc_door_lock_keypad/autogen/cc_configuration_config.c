/*******************************************************************************
 * @file
 * Command Class Configuration Parameter
 * @remarks This file is auto generated
 * @copyright 2022 Silicon Laboratories Inc.
 *******************************************************************************
 * # License
 * <b>Copyright 2022 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/
// -----------------------------------------------------------------------------
//                   Includes
// -----------------------------------------------------------------------------
#include <string.h>
#include <stdbool.h>
#include <ZW_typedefs.h>
#include <SizeOf.h>
#include <ZAF_file_ids.h>
#include <CC_Configuration.h>
#include <cc_configuration_config_api.h>

// -----------------------------------------------------------------------------
//                Macros and Typedefs
// -----------------------------------------------------------------------------
#define ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(x) (ZAF_FILE_ID_CC_CONFIGURATION_BASE + x)

// -----------------------------------------------------------------------------
//                Static Variables
// -----------------------------------------------------------------------------

/*
 * This array must be sorted by "number". The Z-Wave Command Class Configurator (Z3C) will sort
 * the array, but if modified manually after generation, make sure to keep it sorted by "number".
 */
static const cc_config_parameter_metadata_t parameter_pool[] = {
  {
    .number            = 1,
    .next_number       = 2,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(0),
    .migration_handler = NULL,

    .attributes = {
      .name = "Volume Control",
      .info = "Volume Control",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,     //No sound
      .max_value.as_uint8 = 0x03,     //No Sound except for Major Alerts 
      .default_value.as_uint8 = 0x02, //100% Volume
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 2,
    .next_number       = 3,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(1),
    .migration_handler = NULL,

    .attributes = {
      .name = "Auto Relock on/off",
      .info = "Auto Relock on/off",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,     //Off
      .max_value.as_uint8 = 0XFF,     //On
      .default_value.as_uint8 = 0x00, //Off
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 3,
    .next_number       = 4,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(2),
    .migration_handler = NULL,

    .attributes = {
      .name = "Auto Relock timer",
      .info = "Auto Relock timer",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x01,     //1 sec.
      .max_value.as_uint8 = 0x63,     //99 sec
      .default_value.as_uint8 = 0x1E, //30 sec
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 4,
    .next_number       = 5,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(3),
    .migration_handler = NULL,

    .attributes = {
      .name = "Wrong Code Entry Limit",
      .info = "Wrong Code Entry Limit",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x03,     //3 times
      .max_value.as_uint8 = 0x0A,     //10 times
      .default_value.as_uint8 = 0x05, //5 times
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 5,
    .next_number       = 6,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(4),
    .migration_handler = NULL,

    .attributes = {
      .name = "Audio Alarm Duration/Pattern",
      .info = "Audio Alarm Duration/Pattern (applies to tamper, jamming, ajar)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //No audio alarm
      .max_value.as_uint8 = 0x03,      //10 sec x 1
      .default_value.as_uint8 = 0x01,  //3 seconds x 1
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 6,
    .next_number       = 7,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(5),
    .migration_handler = NULL,

    .attributes = {
      .name = "Press random 2 Digit when wake keypad",
      .info = "Press random 2 Digit when wake keypad",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //OFF (normally utilised for blind user)
      .max_value.as_uint8 = 0xFF,      //On
      .default_value.as_uint8 = 0xFF,  //On
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 7,
    .next_number       = 8,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(6),
    .migration_handler = NULL,

    .attributes = {
      .name = "Lock Out time ",
      .info = "Lock Out time (after wrong code entries)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x0A,      //10 sec
      .max_value.as_uint8 = 0x63,      //99 sec
      .default_value.as_uint8 = 0x3C,  //60 sec
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 8,
    .next_number       = 9,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(7),
    .migration_handler = NULL,

    .attributes = {
      .name = "Operating Mode",
      .info = "Operating Mode",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //normal mode
      .max_value.as_uint8 = 0x03,      //passage mode
      .default_value.as_uint8 = 0x00,  //normal mode
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 9,
    .next_number       = 10,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(8),
    .migration_handler = NULL,

    .attributes = {
      .name = "Lock MAC part 1",
      .info = "Lock MAC part 1(Used for Offline PIN)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,            //Min val
      .max_value.as_uint32 = 0xFFFFFFFF,      //Max val
      .default_value.as_uint32 = 0xABCDEFFF,  //Def val
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 10,
    .next_number       = 11,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(9),
    .migration_handler = NULL,

    .attributes = {
      .name = "Lock MAC part 2",
      .info = "Lock MAC part 2(Used for Offline PIN)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,            //Min val
      .max_value.as_uint32 = 0xFFFFFFFF,      //Max val
      .default_value.as_uint32 = 0x123456FF,  //Def val
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 11,
    .next_number       = 12,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(10),
    .migration_handler = NULL,

    .attributes = {
      .name = "One Touch Locking",
      .info = "One Touch Locking(not valid in Auto Lock mode)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Off
      .max_value.as_uint8 = 0xFF,      //Hold 0.5 sec to prevent accidental wake
      .default_value.as_uint8 = 0xFF,  //On
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 12,
    .next_number       = 13,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(11),
    .migration_handler = NULL,

    .attributes = {
      .name = "Internal panel button functionality",
      .info = "Internal panel button functionality",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //No function, button disabled
      .max_value.as_uint8 = 0x02,      //Operate the motor to lock/unlock 
      .default_value.as_uint8 = 0x01,  //Privacy button
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 13,
    .next_number       = 14,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(12),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reserved_0",
      .info = "Reserved_0",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //No function, button disabled
      .max_value.as_uint8 = 0xFF,      //Operate the motor to lock/unlock 
      .default_value.as_uint8 = 0xFF,  //Privacy button
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 14,
    .next_number       = 15,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(13),
    .migration_handler = NULL,

    .attributes = {
      .name = "One Touch Locking",
      .info = "One Touch Locking 2nd attempt timer when initially door ajar",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Off
      .max_value.as_uint8 = 0x1E,      //30 sec
      .default_value.as_uint8 = 0x0A,  //10 sec
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 15,
    .next_number       = 16,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(14),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reset to Factory Defaults",
      .info = "Reset to Factory Defaults",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Not using
      .max_value.as_uint8 = 0xFF,      //
      .default_value.as_uint8 = 0x00,  //Not using
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 16,
    .next_number       = 17,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(15),
    .migration_handler = NULL,

    .attributes = {
      .name = "RFID reading Effect",
      .info = "RFID reading Effect",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Wake to read RFID
      .max_value.as_uint8 = 0xFF,      //Auto read RFID without keypad wake
      .default_value.as_uint8 = 0x00,  //Wake to read RFID
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 17,
    .next_number       = 18,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(16),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reserved_1",
      .info = "Reserved_1",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //
      .max_value.as_uint8 = 0xFF,      //
      .default_value.as_uint8 = 0x00,  //
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 18,
    .next_number       = 19,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(17),
    .migration_handler = NULL,

    .attributes = {
      .name = "Door Position Status ",
      .info = "Door Position Status (DPS) enabled or disabled",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Disabled 
      .max_value.as_uint8 = 0xFF,      //Enabled 
      .default_value.as_uint8 = 0x00,  //Disabled 
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 19,
    .next_number       = 20,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(18),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reserved_2",
      .info = "Reserved_2",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Disabled 
      .max_value.as_uint8 = 0xFF,      //Enabled 
      .default_value.as_uint8 = 0x00,  //Disabled 
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 20,
    .next_number       = 21,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(19),
    .migration_handler = NULL,

    .attributes = {
      .name = "Door not in frame timer",
      .info = "Door not in frame (door left ajar) timer",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //No Alert
      .max_value.as_uint8 = 0x63,      //99 minutes
      .default_value.as_uint8 = 0x00,  //No Alert
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 21,
    .next_number       = 22,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(20),
    .migration_handler = NULL,

    .attributes = {
      .name = "LED outside panel Control",
      .info = "LED outside panel Control (border LED)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //LED off
      .max_value.as_uint8 = 0x01,      //LED on
      .default_value.as_uint8 = 0x01,  //LED on
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 22,
    .next_number       = 23,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(21),
    .migration_handler = NULL,

    .attributes = {
      .name = "Deadbolt allowed to extend when door is Ajar",
      .info = "Deadbolt allowed to extend when door is Ajar (not in frame)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //No means cannot lock door if door not in frame
      .max_value.as_uint8 = 0xFF,      //Yes mean can lock door if door not in frame
      .default_value.as_uint8 = 0x00,  //No means 
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 23,
    .next_number       = 24,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(22),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reserved_3",
      .info = "Reserved_3",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //
      .max_value.as_uint8 = 0xFF,      //
      .default_value.as_uint8 = 0x00,  //
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 24,
    .next_number       = 25,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(23),
    .migration_handler = NULL,

    .attributes = {
      .name = "Offline PIN support",
      .info = "Offline PIN support(Algorithm logic)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Off
      .max_value.as_uint8 = 0x14,      //avaliable algo pin banks
      .default_value.as_uint8 = 0x00,  //Off
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 25,
    .next_number       = 26,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(24),
    .migration_handler = NULL,

    .attributes = {
      .name = "BLE Support",
      .info = "BLE Support",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,      //Off
      .max_value.as_uint8 = 0xFF,      //On
      .default_value.as_uint8 = 0x00,  //Off
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 26,
    .next_number       = 27,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(25),
    .migration_handler = NULL,

    .attributes = {
      .name = "Lock ID for use with Offline PIN",
      .info = "Lock ID for use with Offline PIN",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,            //Min
      .max_value.as_uint32 = 0xFFFFFFFF,      //Max
      .default_value.as_uint32 = 0x01020304,  //Def
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 27,
    .next_number       = 28,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(26),
    .migration_handler = NULL,

    .attributes = {
      .name = "Base Time",
      .info = "Base Time(used for Offline PIN)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,        //Min
      .max_value.as_uint32 = 0xFFFFFFFF,  //Max
      .default_value.as_uint32 = 0x00,    //Def
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 28,
    .next_number       = 29,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(27),
    .migration_handler = NULL,

    .attributes = {
      .name = "Odometer Reading",
      .info = "Base Time(how many time operated by motor)",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,        //Min
      .max_value.as_uint32 = 0xFFFFFFFF,  //Max
      .default_value.as_uint32 = 0x00,    //Def
      .flags.read_only = 1,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 29,
    .next_number       = 30,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(28),
    .migration_handler = NULL,

    .attributes = {
      .name = "Reserved_4",
      .info = "Reserved_4",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //Min
      .max_value.as_uint8 = 0xFF,        //Max
      .default_value.as_uint8 = 0x00,    //Def
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 30,
    .next_number       = 31,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(29),
    .migration_handler = NULL,

    .attributes = {
      .name = "Wallet NFC functionality",
      .info = "Wallet NFC functionality",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //Off
      .max_value.as_uint8 = 0x05,        //Dual security required
      .default_value.as_uint8 = 0x04,    //All wallet on
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 31,
    .next_number       = 32,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(30),
    .migration_handler = NULL,

    .attributes = {
      .name = "Wallet Logic Type",
      .info = "Wallet Logic Type",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //Online (whitelist)
      .max_value.as_uint8 = 0xFF,        //Offline (Data on Credential)
      .default_value.as_uint8 = 0x00,    //Online (whitelist)
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 32,
    .next_number       = 33,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(31),
    .migration_handler = NULL,

    .attributes = {
      .name = "Apple Wallet Operation Mode",
      .info = "Apple Wallet Operation Mode",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //On on touch 
      .max_value.as_uint8 = 0xFF,        //Always on 
      .default_value.as_uint8 = 0x00,    //On on touch 
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
  {
    .number            = 33,
    .next_number       = 34,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(32),
    .migration_handler = NULL,

    .attributes = {
      .name = "Terminal authentication request",
      .info = "Terminal authentication request",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //No authentication
      .max_value.as_uint8 = 0x01,        //Authentication Needed (FaseID, touchID, ...)
      .default_value.as_uint8 = 0x00,    //No Authentication
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
    {
    .number            = 34,
    .next_number       = 35,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(33),
    .migration_handler = NULL,

    .attributes = {
      .name = "NFC Chip Power Control",
      .info = "NFC Chip Power Control",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,        //Off
      .max_value.as_uint8 = 0x02,        //On
      .default_value.as_uint8 = 0x02,    //Off
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
      {
    .number            = 35,
    .next_number       = 36,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(34),
    .migration_handler = NULL,

    .attributes = {
      .name = "TCI Reader Value",
      .info = "TCI Reader Value",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,        //
      .max_value.as_uint32 = 0xffffffff,        //
      .default_value.as_uint32 = 0x00,    //
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },
      {
    .number            = 36,
    .next_number       = 37,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(35),
    .migration_handler = NULL,

    .attributes = {
      .name = "ReaderID Value",
      .info = "ReaderID Value",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,        //
      .max_value.as_uint32 = 0xffffffff,        //
      .default_value.as_uint32 = 0x00,    //
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },  
      {
    .number            = 37,
    .next_number       = 38,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(36),
    .migration_handler = NULL,

    .attributes = {
      .name = "Battery levels thresholds",
      .info = "Battery levels thresholds",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_32_BIT,
      .min_value.as_uint32 = 0x00,        
      .max_value.as_uint32 = 0xffffffff,        
      .default_value.as_uint32 = 0x00,    
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  },  
  {
    .number            = 38,
    .next_number       = 39,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(37),
    .migration_handler = NULL,

    .attributes = {
      .name = "Time Drift Compensation",
      .info = "Time Drift Compensation",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,       
      .max_value.as_uint8 = 0xFF,        
      .default_value.as_uint8 = 0x2F,    //default value (+47 second per month)
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  }, 
    {
    .number            = 39,
    .next_number       = 0,
    .file_id           = ZAF_FILE_ID_CC_CONFIGURATION_WITH_OFFSET(38),
    .migration_handler = NULL,

    .attributes = {
      .name = "Random weekly reboot control",
      .info = "Random weekly reboot control",
      .format = CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER,
      .size = CC_CONFIG_PARAMETER_SIZE_8_BIT,
      .min_value.as_uint8 = 0x00,       
      .max_value.as_uint8 = 0xFF,        
      .default_value.as_uint8 = 0x00,    // reboot off
      .flags.read_only = 0,
      .flags.altering_capabilities = 0,
      .flags.advanced = 0,
    },
  }, 
};

static const cc_configuration_t default_configuration = {
  .numberOfParameters = sizeof_array(parameter_pool),
  .parameters         = parameter_pool
};

// -----------------------------------------------------------------------------
//              Public Function Definitions
// -----------------------------------------------------------------------------

cc_configuration_t const*
cc_configuration_get_configuration(void)
{
  return &default_configuration;
}
// -----------------------------------------------------------------------------
//              Static Function Definitions
// -----------------------------------------------------------------------------
