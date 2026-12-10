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
#include <string.h>
#define TEMP_X_POS 30
#define PDROM_X_POS 10
#define SENSOR_X_POS 0
#define DS18B20_IDENTIFIER 0x28
#define DS18S20_IDENTIFIER 0x10


static char convert_to_ascii(uint8_t byte){
   int nibble =  byte & 0x0F;
   if(nibble < 10) {
      return nibble + '0';
   }
   return (nibble -10) + 'A';
}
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
      TempSensorNode *temp_sensor = temp_sensors[0];
      const int START_INDEX = 1;
      int i = START_INDEX;
      GUI_clear(WHITE);
      lcdGotoXY(SENSOR_X_POS, 0);
      lcdPrintS("Sensor");
      lcdGotoXY(PDROM_X_POS, 0);
      lcdPrintS("PDROM");
      lcdGotoXY(TEMP_X_POS, 0);
      lcdPrintS("Temp. [C]");

      while (1) { //Todo while no error
         uint8_t scratchpad[SCRATHPAD_SIZE] = {};
         read_temp(temp_sensor -> rom, scratchpad);
         for(int i = 0; i < SCRATHPAD_SIZE; i++){
            printf("%02X ", scratchpad[i]);
         }
         int16_t temp = (int16_t)(scratchpad[0] | (scratchpad[1] << BYTE));
         double t_celsius = temp / DS18B20_TEMP_DIVIDER; //TODO check for the other sensor
         if(temp_sensor -> has_info_line_printed != 1) 
         {
            temp_sensor -> has_info_line_printed = 1;
            lcdGotoXY(SENSOR_X_POS, i);
            printf("%x \r\n", temp_sensor -> rom[0]);
            if(temp_sensor -> rom[0] == DS18B20_IDENTIFIER ) {
               lcdPrintS("DS18B20");
            } else if (temp_sensor -> rom[0] == DS18S20_IDENTIFIER){
               lcdPrintS("DS18S20");
            }
            lcdGotoXY(PDROM_X_POS, i);
            printf("Scratchpad: ");

            char buf[EIGHT_BYTE *2] = {};
            for(int i = 1; i < SCRATHPAD_SIZE;i++) {
               printf("%x ", scratchpad[i]);
               int buf_idx = (i-1) * 2;
               buf[buf_idx+1] = convert_to_ascii(scratchpad[i]);
               buf[buf_idx] = convert_to_ascii((scratchpad[i] >> 4));
            }
            buf[EIGHT_BYTE] = NULL;
            lcdPrintS(buf);
         }
         printf("\r\n");

         char buf[EIGHT_BYTE] = {};
         snprintf(buf, sizeof(buf), "%.02f",t_celsius);
         lcdGotoXY(TEMP_X_POS, i);
         lcdPrintS(buf);
         if(temp_sensor -> next != NULL){
            ++i;
            temp_sensor = temp_sensor -> next;
         } else {
            i = START_INDEX;
            temp_sensor = temp_sensors[0];
         }
      }

   }
}

