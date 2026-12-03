#include "io.h"
#include <stddef.h>
#include <stdint.h>
#include "mydelay.h"


void write_bit(uint8_t bit) {
    if(bit) {
        set_pin1_low();
        delay_us(6);
        set_pin1_high();
        delay_us(64);
    } else {
        set_pin1_low();
        delay_us(60);
        set_pin1_high();
        delay_us(10);
    }
}
uint8_t read_bit() {
    set_pin1_low();
    delay_us(6);
    set_pin1_input();
    delay_us(9);
    uint8_t bit = read_pin1();
    delay_us(55);
    set_pin1_output();
    set_pin1_high();
    return bit;
}
uint8_t reset(){
    set_pin1_low();
    delay_us(480);
    set_pin1_high();
    delay_us(70);
    uint8_t bit = read_pin1();
    delay_us(410);
    return bit;
}

void write_byte(uint8_t b) {
    for(int i = 0; i < 8;i++) {
        write_bit((b >> i) & 1U);
    }
}
uint8_t read_byte(){
    uint8_t byte = 0;
    for(int i = 0; i < 8;i++) {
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

void read_temp(const uint8_t *rom, uint8_t *scratchpad)
{
    reset();
    write_byte(0x55);
    write_bytes( rom, 8);
    write_byte(0x44);
    set_pin1_push_pull();
    set_pin1_high();
    delay_ms(750);
    reset();
    write_byte(0x55);
    write_bytes( rom, 8);
    write_byte(0xbe);
    read_bytes(scratchpad, 9);
}
