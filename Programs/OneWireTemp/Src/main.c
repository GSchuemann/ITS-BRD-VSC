/**
 ******************************************************************************
 * @file    main.c
 * @author  Franz Korf
 * @brief   Kleines Testprogramm fuer neu erstelle Fonts.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include "init.h"
#include "lcd.h"
#include "stm32f4xx_hal.h"
#include "io.h"
#include "mydelay.h"
#include "onewire_tree_search.h"

#include "onewire.h"
#include "timer.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
   static TempSensorNode *temp_sensors[1] = {NULL}; //Address of linked lists for sensors!
   initITSboard(); // Initialisierung des ITS Boards
   initTimer();
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false); // Initialisierung des LCD Boards mit Touch
   set_pin_default();
   begin_tree_search(temp_sensors);
   reset();
   while (1) {
      uint8_t buf[ROM_SIZE] = {};
      read_bytes(buf, sizeof(buf) / sizeof(*buf));
      for(int i = 0; i < ROM_SIZE; i++){
         printf("%02X ", buf[i]);
      }
      validate_crc(buf);
      TempSensorNode temp_sensor = *temp_sensors[0]; 
      int i = 0;
      while (1) {
         uint8_t scratchpad[SCRATHPAD_SIZE] = {};
         read_temp(temp_sensor.rom, scratchpad);
         for(int i = 0; i < SCRATHPAD_SIZE; i++){
            printf("%02X ", scratchpad[i]);
         }
         int16_t temp = (int16_t)(scratchpad[0] | (scratchpad[1] << BYTE));
         double t_celsius = temp / DS18B20_TEMP_DIVIDER; //TODO check for the other sensor
         char buf[EIGHT_BYTE] = {};
         snprintf(buf, sizeof(buf), "%.02f",t_celsius);
         lcdGotoXY(0, i);
         lcdPrintS(buf);
         printf("Temp = %.02f *C\r\n", t_celsius);
         if(temp_sensor.next != NULL){
            ++i;
            temp_sensor = *temp_sensor.next;
         } else {
            i = 0;
            temp_sensor = *temp_sensors[0];
         }
      }

   }
}

