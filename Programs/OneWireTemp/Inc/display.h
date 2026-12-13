#ifndef  display_h
#define display_h
#include "onewire.h"

void print_temp_on_display(const uint8_t *scratchpad,
                                  TempSensorNode *temp_sensor,
                                  uint8_t row_number);
void set_up_screen();
void print_error(OwStatus error);
#endif