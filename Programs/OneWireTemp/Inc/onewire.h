#ifndef onewire
#define onewire 
#include <stdint.h>
#include <stddef.h>
void write_bit(uint8_t bit) ;
uint8_t read_bit();
uint8_t reset();
void write_byte(uint8_t b);
uint8_t read_byte();
void write_bytes( const uint8_t *byte, size_t length);
void read_bytes(uint8_t *byte, size_t length);
void read_temp(const uint8_t *rom, uint8_t *scratchpad);
#endif