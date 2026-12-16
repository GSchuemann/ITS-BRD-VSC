#ifndef onewire_h
#define onewire_h
#include "LCD_general.h"
#include "ow_status.h"
#include <stddef.h>
#include <stdint.h>

#define CMD_SEARCH_ROM 0xF0
#define CMD_READ_ROM 0x33
#define CMD_MATCH_ROM 0x55
#define CMD_SKIP_ROM 0xCC
#define CMD_ALARM_SEARCH 0xEC
#define CMD_CONVERT_T 0x44
#define CMD_WRITE_SCRATCHPAD 0x4E
#define CMD_READ_SCRATCHPAD 0xBE
#define CMD_COPY_SCRATCHPAD 0x48
#define CMD_RECALL_E2 0xB8
#define CMD_READ_POWER_SUPPLY 0xB4
#define EIGHT_BYTE 64
#define SIX_BYTE 48

#define BYTE 8
#define ROM_SIZE 8
#define SCRATCHPAD_SIZE 9
#define DS18B20_TEMP_DIVIDER 16.0
typedef struct TempSensorNode {
   uint8_t rom[ROM_SIZE];
   uint8_t has_info_line_printed;
   struct TempSensorNode *next;
} TempSensorNode;
/**
 ****************************************************************************************
 *  @brief      Writes a bit to the onewire sensors
 * *
 *  @return     void
 ****************************************************************************************/
void write_bit(uint8_t bit);
/**
 ****************************************************************************************
 *  @brief      Reads a bit from the onewire sensors +
 * *
 *  @return     void
 ****************************************************************************************/
uint8_t read_bit();
/**
 ****************************************************************************************
 *  @brief      Resets all connected sensors.
 * *
 * *
 *  @return     void
 ****************************************************************************************/
uint8_t reset();
/**
 ****************************************************************************************
 *  @brief      Writes a Byte (i-Bit) to the onewire sensors.
 * *
 *  @return     void
 ****************************************************************************************/
void write_byte(uint8_t byte);
/**
 ****************************************************************************************
 *  @brief      Reads a byte from the onewire Sensors.
 * *
 *  @return     byte
 ****************************************************************************************/
uint8_t read_byte();
/**
 ****************************************************************************************
 *  @brief      Writes multiples Bytes to the Sensors
 * *
 *  @param      byte a pointer to bytes, that should be written. length: number of bytes to be written.
 * *
 *  @return     void
 ****************************************************************************************/
void write_bytes(const uint8_t *byte, size_t length);
/**
 ****************************************************************************************
 *  @brief      Reads multiple Bytes from the onewire sensors
 * *
 *  @param      byte, pointer to the memory where read bytes are stored. length: number of bytes to be read.
 * *
 *  @return     void
 ****************************************************************************************/
void read_bytes(uint8_t *byte, size_t length);
/**
 ****************************************************************************************
 *  @brief      Reads temperature from a specified sensor. 
 * *
 *  @param      rom: Rom Code for the sensor, where the temp should be read from. scratchpad: Srcatchpad, where sensor Response is written to.
 * *
 *  @return     void
 ****************************************************************************************/
void read_temp(const uint8_t *rom, uint8_t *scratchpad);
/**
 ****************************************************************************************
 *  @brief      Starts Temperature Measurement on a specified Sensors.
 * *
 *  @param      rom: Rom Code for the sensor where the temp measurement should be started.
 * *
 *  @return     void
 ****************************************************************************************/
void start_meas(const uint8_t *rom);
/**
 ****************************************************************************************
 *  @brief      Validates the CRC (Onewire Specific Check Sum)
 * *
 *  @param      bytes, for which the CRC is valdiated, The CRC that is validated against must be the lsb.
 *              length: number of the byte array for which the CRC is validated. Usually for ROM 8, Scrachtpad 9.
 * *
 *  @return     OwStatus, if CRC is correct "OW_OK", else "OW_CRC_INVALID"
 ****************************************************************************************/
OwStatus validate_crc(const uint8_t *bytes, uint8_t length);
/**
 ****************************************************************************************
 *  @brief      Starts the measurement of all connected temp sensors.
 * *
 *  @return     void
 ****************************************************************************************/
void start_meas_all(void);

#endif