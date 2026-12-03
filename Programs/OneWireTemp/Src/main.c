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

#include "onewire.h"
#include "timer.h"
#include <stdint.h>
#include <stdio.h>
int main(void) {
   uint8_t roms[4][8] = {
      {0x28,0xB2, 0xC7,0x54,0x0F,0x00,0x00,0x8D}
   ,{0x28,0xB2,0xA1,0x54,0x0F,0x00,0x00,0x00}
   ,{0x28,0x48,0xC5,0x54,0x0F,0x00,0x00,0xB3}
   ,{0x28, 0xDC, 0x77 ,0x54, 0x0F, 0x00, 0x00,0x12}
};
   initITSboard(); // Initialisierung des ITS Boards
   initTimer();
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false); // Initialisierung des LCD Boards mit Touch
   set_pin_default();

   // Test in Endlosschleife
   const int POLL_DELAY = 1000;


   while (1) {
      reset();
      write_byte(0x33);;
      uint8_t buf[8] = {};
      read_bytes(buf, sizeof(buf) / sizeof(*buf));
      for(int i = 0; i < 8; i++){
         printf("%02X ", buf[i]);
      }
      printf("\r\n");

      for(int i = 0; i < 4; i++)
      {
         printf("%d. ", i + 1);

         uint8_t scratchpad[9] = {};
         read_temp(roms[i], scratchpad);
         for(int i = 0; i < 9; i++){
            printf("%02X ", scratchpad[i]);
         }
         
         int16_t temp = scratchpad[0] | (scratchpad[1] << 8);
         double t_celsius = temp / 16.0;
         printf("Temp = %.02f *C\r\n", t_celsius);
      }

      HAL_Delay(POLL_DELAY);
   }
}

// EOF
