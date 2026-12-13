#ifndef ow_delay_h
#define ow_delay_h
#include <stdint.h>
/**
 ****************************************************************************************
 *  @brief      The executions of the programm is delayed for the specified duration in millisecondes
 * *
 *  @param      ms to be delays
 **
 *  @return     void
 ****************************************************************************************/
void delay_ms(uint32_t);
/**
 ****************************************************************************************
 *  @brief      The executions of the programm is delayed for the specified duration in microsends
 * *
 *  @param      us to be delays
 **
 *  @return     void
 ****************************************************************************************/
void delay_us(uint32_t);
#endif