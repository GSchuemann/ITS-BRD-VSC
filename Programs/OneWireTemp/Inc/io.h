#ifndef io
#define io
#include <stdint.h>

void set_pin_default();
void set_pin1_input();

void set_pin1_output() ;

void set_pin1_low() ;

void set_pin1_high() ;
void set_pin1_push_pull() ;

void set_pin1_open_drain() ;
uint32_t read_pin1() ;
#endif