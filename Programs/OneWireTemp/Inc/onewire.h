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
#define CMD_COPY_SCRACTHPAD 0x48
#define CMD_RECALL_E2 0xB8
#define CMD_READ_POWER_SUPPLY 0xB4
#define EIGHT_BYTE 64
#define SIX_BYTE 48

#define BYTE 8
#define ROM_SIZE 8
#define SCRATHPAD_SIZE 9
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
uint8_t reset();
void write_byte(uint8_t byte);
uint8_t read_byte();
void write_bytes(const uint8_t *byte, size_t length);
void read_bytes(uint8_t *byte, size_t length);
void read_temp(const uint8_t *rom, uint8_t *scratchpad);
void start_meas(const uint8_t *rom);
OwStatus validate_crc(const uint8_t *rom_code, uint8_t length);
void start_meas_all(void);

#endif