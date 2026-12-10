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
#include "io.h"
#include "lcd.h"
#include "mydelay.h"
#include "onewire_tree_search.h"
#include "stm32f4xx_hal.h"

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
#define BASE_TEN_NUMBERS 10
#define NIBBLE 0x0F
#define SERIAL_LENGTH_IN_BYTES 6
#define FIVE_SECONDS_IN_MS 5000

static char convert_to_ascii(uint8_t byte) {
   int nibble = byte & NIBBLE;
   if (nibble < BASE_TEN_NUMBERS) {
      return nibble + '0';
   }
   return (nibble - BASE_TEN_NUMBERS) + 'A';
}
static void set_up_screen() {
   GUI_clear(WHITE);
   lcdGotoXY(SENSOR_X_POS, 0);
   lcdPrintS("Sensor");
   lcdGotoXY(PDROM_X_POS, 0);
   lcdPrintS("PDROM");
   lcdGotoXY(TEMP_X_POS, 0);
   lcdPrintS("Temp. [C]");
}
static void print_temp_on_display(const uint8_t *scratchpad,
                                  TempSensorNode *temp_sensor,
                                  const uint8_t ROW_NUMBER) {
   int16_t temp = (int16_t)(scratchpad[0] | (scratchpad[1] << BYTE));
   double t_celsius =
       temp / DS18B20_TEMP_DIVIDER; // TODO check for the other sensor
   if (temp_sensor->has_info_line_printed != 1) {
      temp_sensor->has_info_line_printed = 1;
      lcdGotoXY(SENSOR_X_POS, ROW_NUMBER);
      if (temp_sensor->rom[0] == DS18B20_IDENTIFIER) {
         lcdPrintS("DS18B20");
      } else if (temp_sensor->rom[0] == DS18S20_IDENTIFIER) {
         lcdPrintS("DS18S20");
      }
      lcdGotoXY(PDROM_X_POS, ROW_NUMBER);
      char buf[SERIAL_LENGTH_IN_BYTES + 1] = {};
      for (int i = 1; i < BYTE - 1; i++) {
         int buf_idx = (i - 1) * 2;
         buf[buf_idx + 1] = convert_to_ascii(temp_sensor->rom[i]);
         buf[buf_idx] = convert_to_ascii((temp_sensor->rom[i] >> 4));
      }
      buf[SERIAL_LENGTH_IN_BYTES] = NULL;
      lcdPrintS(buf);
   }
   char buf[EIGHT_BYTE] = {};
   snprintf(buf, sizeof(buf), "%.02f", t_celsius);
   lcdGotoXY(TEMP_X_POS, ROW_NUMBER);
   lcdPrintS(buf);
}
int main(void) {
   static TempSensorNode *temp_sensors = NULL;      // Address of linked lists for sensors!
   initITSboard(); // Initialisierung des ITS Boards
   initTimer();
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false);               // Initialisierung des LCD Boards mit Touch
   set_pin_default();
   int error = 0;
   while (1) { // endless loop
      set_up_screen();
      if (error) {
         free_temp_sensor_nodes(&temp_sensors);
      }
      error = begin_tree_search(&temp_sensors);
      if (error) {
         GUI_clear(WHITE);
         lcdGotoXY(0, 0);
         lcdPrintS("Es konnte kein Speicher für einen Temperatursensor "
                   "allokiert werden. Oder die CRC Validierung ist "
                   "fehlgeschlagen. Prozess wird in 5 Sek. neu gestartet.");
         delay_ms(FIVE_SECONDS_IN_MS);
      }
      reset();
      TempSensorNode *temp_sensor = temp_sensors;
      const int START_INDEX = 1;
      // NOLINTBEGIN
      int i = START_INDEX;
      // NOLINTEND


      start_meas_all();
      while (!error) {
         if(temp_sensor == NULL){
            error = 1;
            break;
         }

         uint8_t scratchpad[SCRATHPAD_SIZE] = {};
            read_temp(temp_sensor->rom, scratchpad);
            error = validate_crc(scratchpad, SCRATHPAD_SIZE);
            if (error) {
               break;
            };
            print_temp_on_display(scratchpad, temp_sensor, i);

         if (temp_sensor->next != NULL) {
            ++i;
            temp_sensor = temp_sensor->next;
         } else {
            start_meas_all();
            i = START_INDEX;
            temp_sensor = temp_sensors;
         }
      }
   }
}
