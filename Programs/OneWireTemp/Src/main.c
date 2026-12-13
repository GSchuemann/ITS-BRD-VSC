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
#include "ow_delay.h"
#include "onewire_tree_search.h"
#include "ow_status.h"

#include "onewire.h"
#include "timer.h"
#include <stdint.h>
#include "display.h"
#include <string.h>




int main(void) {
   static TempSensorNode *temp_sensors = NULL;      // Address of linked lists for sensors!
   initITSboard(); // Initialisierung des ITS Boards
   initTimer();
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false);               // Initialisierung des LCD Boards mit Touch
   set_pin_default();
   OwStatus status = OW_OK;
   set_up_screen();
   while (1) { // endless loop
      if (status != OW_OK) {
         free_temp_sensor_nodes(&temp_sensors);
      }
      if (status != OW_OK) {
         print_error(status);
      }
      status = begin_tree_search(&temp_sensors);
      if (status != OW_OK) {
         print_error(status);
      }
      reset();
      TempSensorNode *temp_sensor = temp_sensors;
      const int START_INDEX = 1;
      // NOLINTBEGIN
      int i = START_INDEX;
      // NOLINTEND

      start_meas_all();
      while (status == OW_OK) {
         if(temp_sensor == NULL){
            status = OW_NO_TEM_SENSORS;
            break;
         }
         uint8_t scratchpad[SCRATHPAD_SIZE] = {};
            read_temp(temp_sensor->rom, scratchpad);
            status = validate_crc(scratchpad, SCRATHPAD_SIZE);
            if (status != OW_OK) {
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
