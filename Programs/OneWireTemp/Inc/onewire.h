#ifndef onewire
#define onewire 
#include <stdint.h>
#include <stddef.h>

#define  CMD_SEARCH_ROM 0xF0
#define  CMD_READ_ROM 0x33
#define  CMD_MATCH_ROM 055
#define  CMD_SKIP_ROM 0xCC
#define  CMD_ALARM_SEARCH 0xEC
#define  CMD_CONVERT_T 0x44
#define  CMD_WRITE_SCRATCHPAD 0x4E
#define  CMD_READ_SCRATCHPAD 0xBE
#define  CMD_COPY_SCRACTHPAD 0x48
#define  CMD_RECALL_E2 0xB8
#define CMD_READ_POWER_SUPPLY 0xB4

void write_bit(uint8_t bit) ;
uint8_t read_bit();
uint8_t reset();
void write_byte(uint8_t b);
uint8_t read_byte();
void write_bytes( const uint8_t *byte, size_t length);
void read_bytes(uint8_t *byte, size_t length);
void read_temp(const uint8_t *rom, uint8_t *scratchpad);
uint8_t validate_crc(uint8_t *crc);

#endif