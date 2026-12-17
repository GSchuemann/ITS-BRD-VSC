/**
 ******************************************************************************
 * @file    onewire.c
 * @author  Georg Schümann, Xuan Hoang Duy Trinh
 * @brief   Steuert die OneWire-Kommunikation und liest Temperaturdaten aus.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "onewire.h"
#include "io.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "ow_delay.h"
#include "ow_status.h"


#define RESET_PULS_DELAY 480
#define PRESENCE_PULS_DELAY 110
#define TEMP_READ_DELAY 750
#define WRITE_SLOT_ONE 6
#define WRITE_SLOT_ZERO 60
#define WRITE_SLOT_MAX_SAMPLE_TIME 75
#define READ_TIME_SLOT 6
#define MAX_READ_TIME_SLOT 60
#define READ_SAMPLE_TIME 9
#define MAX_READ_SAMPLE_TIME 15


const uint8_t CRC_LOOKUP[256] = {
0, 94, 188, 226, 97, 63, 221, 131, 194, 156, 126, 32, 163, 253, 31,
65,
157, 195, 33, 127, 252, 162, 64, 30, 95, 1, 227, 189, 62, 96, 130,
220,
35, 125, 159, 193, 66, 28, 254, 160, 225, 191, 93, 3, 128, 222, 60,
98,
190, 224, 2, 92, 223, 129, 99, 61, 124, 34, 192, 158, 29, 67, 161,
255,
70, 24, 250, 164, 39, 121, 155, 197, 132, 218, 56, 102, 229, 187, 89,
7,
219, 133, 103, 57, 186, 228, 6, 88, 25, 71, 165, 251, 120, 38, 196,
154,
101, 59, 217, 135, 4, 90, 184, 230, 167, 249, 27, 69, 198, 152, 122,
36,
248, 166, 68, 26, 153, 199, 37, 123, 58, 100, 134, 216, 91, 5, 231,
185,
140, 210, 48, 110, 237, 179, 81, 15, 78, 16, 242, 172, 47, 113, 147,
205,
17, 79, 173, 243, 112, 46, 204, 146, 211, 141, 111, 49, 178, 236, 14,
80,
175, 241, 19, 77, 206, 144, 114, 44, 109, 51, 209, 143, 12, 82, 176,
238,
50, 108, 142, 208, 83, 13, 239, 177, 240, 174, 76, 18, 145, 207, 45,
115,
202, 148, 118, 40, 171, 245, 23, 73, 8, 86, 180, 234, 105, 55, 213,
139,
87, 9, 235, 181, 54, 104, 138, 212, 149, 203, 41, 119, 244, 170, 72,
22,
233, 183, 85, 11, 136, 214, 52, 106, 43, 117, 151, 201, 74, 20, 246,
168,
116, 42, 200, 150, 21, 75, 169,
247, 182, 232, 10, 84, 215, 137,
107,53};

void write_bit(uint8_t bit) {
    if(bit) {
        set_pin1_low();
        delay_us(WRITE_SLOT_ONE);
        set_pin1_high();
        delay_us(WRITE_SLOT_MAX_SAMPLE_TIME - WRITE_SLOT_ONE);
    } else {
        set_pin1_low();
        delay_us(WRITE_SLOT_ZERO);
        set_pin1_high();
        delay_us(WRITE_SLOT_MAX_SAMPLE_TIME - WRITE_SLOT_ZERO);
    }
}
uint8_t read_bit() {
    set_pin1_low();
    delay_us(READ_TIME_SLOT);
    set_pin1_input();
    delay_us(READ_SAMPLE_TIME);
    uint8_t bit = read_pin1();
    delay_us(MAX_READ_TIME_SLOT - MAX_READ_SAMPLE_TIME);
    set_pin1_output();
    set_pin1_high();
    return bit;
}
uint8_t reset(){
    set_pin1_low();
    delay_us(RESET_PULS_DELAY);
    set_pin1_high();
    delay_us(PRESENCE_PULS_DELAY);
    uint8_t bit = read_pin1();
    delay_us(RESET_PULS_DELAY - PRESENCE_PULS_DELAY);
    return bit;
}

void write_byte(uint8_t byte) {
    for(int i = 0; i < BYTE;i++) {
        write_bit((byte >> i) & 1U);
    }
}
uint8_t read_byte(){
    uint8_t byte = 0;
    for(int i = 0; i < BYTE;i++) {
        byte |= read_bit() << i;
    }
    return byte;
}

void write_bytes( const uint8_t *byte, size_t length) {
    for(size_t i = 0; i < length;i++) {
        write_byte(byte[i]);
    }
}
void read_bytes(uint8_t *byte, size_t length){
    for(size_t i = 0; i < length;i++) {
        byte[i] = read_byte();
    }
}
OwStatus validate_crc(const uint8_t *bytes,uint8_t length) {
    uint8_t crc = 0;
    for (int i = 0; i < length-1; i++) {
        crc = CRC_LOOKUP[crc ^ bytes[i]];
    }
    if(crc == bytes[length-1]){
        return OW_OK;
    }
    return OW_CRC_INVALID;
}

void start_meas(const uint8_t *rom)
{
    reset();
    write_byte(CMD_MATCH_ROM);
    write_bytes( rom, ROM_SIZE);
    write_byte(CMD_CONVERT_T);
}

void start_meas_all(void)
{   
    reset();
    write_byte(CMD_SKIP_ROM);
    write_byte(CMD_CONVERT_T);
    set_pin1_push_pull();
    set_pin1_high();
    delay_ms(TEMP_READ_DELAY);
    set_pin1_open_drain();
}

void read_temp(const uint8_t *rom, uint8_t *scratchpad) {
    reset();
    write_byte(CMD_MATCH_ROM);
    write_bytes( rom, ROM_SIZE);
    write_byte(CMD_READ_SCRATCHPAD);
    read_bytes(scratchpad, SCRATCHPAD_SIZE);
}
