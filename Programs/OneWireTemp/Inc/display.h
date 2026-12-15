#ifndef  display_h
#define display_h
#include "onewire.h"
/**
 ****************************************************************************************
 *  @brief      Prints Temperature on display. If it's the first time the temp for the sensor is output, Serial Number and Modeltype are also printed
 * *
 *  @param      scratchpad, the temperature is read from the Byte 0 and Byte 1. temp_sensor is for reading the ROM Code and getting Modeltype/Serial from it-
 *               row_number is the row on the x axis of the display where the info is output.
 * *
 *  @return     void
 ****************************************************************************************/
void print_temp_on_display(const uint8_t *scratchpad,
                                  TempSensorNode *temp_sensor,
                                  uint8_t row_number);
                                  /**
 ****************************************************************************************
 *  @brief      Clears the display. Prints the header lines Model, Serial and Temp on the display
 * *

 * *
 *  @return     void
 ****************************************************************************************/
void set_up_screen();
/**
 ****************************************************************************************
 *  @brief      Clears the display. Prints error message corresponding to the status Code.
 * *
 *  @return     void
 ****************************************************************************************/
void print_error(OwStatus error);
#endif