/**
 ******************************************************************************
 * @file    ow_delay.c
 * @author  Georg Schümann, Xuan Hoang Duy Trinh
 * @brief   Erzeugt Verzögerungen in Millisekunden und Mikrosekunden.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "timer.h"
#include <stdint.h>

#define US_PER_MS 1000

void delay_ms(uint32_t delay) {
   uint32_t timestamp = getTimeStamp();
   while (getTimeStamp() - timestamp < delay * US_PER_MS * TICKS_PER_US) {
      // sleeping
   }
}

void delay_us(uint32_t delay) {
   uint32_t timestamp = getTimeStamp();
   while (getTimeStamp() - timestamp < delay * TICKS_PER_US) {
      // sleeping
   }
}