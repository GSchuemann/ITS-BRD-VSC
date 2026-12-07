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
#define EIGHT_BYTE 64
#define  BYTE 8


void search_for_serial(int position, uint8_t *current_serial, uint8_t unresolved_paths[], uint8_t *unhandled_index) {
   // printf("pos %d, pos Mod %d , pos Div %d \r\n", position,position&7,position/8);
   // printf("2 Bits %d\r\n", twoBits);
   uint8_t idx = *unhandled_index;

   switch ((read_bit() << 1) | read_bit()) {
      case 2:
         current_serial[position/8] |= (1) << (position &7);  
         write_bit(1);
         delay_us(2);
         break;
      case 1:
         current_serial[position/8] |= (0) << (position&7);  
         write_bit(0);
         break;
      case 0:
         if(unresolved_paths[idx] == 0 && unresolved_paths[idx+1] == 2 ) {
            current_serial[position/8] |= (1) << (position&7);  
            write_bit(1);
            unresolved_paths[idx] = 1;
         } else if(unresolved_paths[idx] == 0 && unresolved_paths[idx+1] == 1){
            current_serial[position/8] |= (1) << (position&7);  
            write_bit(1);
            unresolved_paths[idx] = 1;
            unresolved_paths[idx+1] = 2;
         } else if(unresolved_paths[idx] == 1 && unresolved_paths[idx +1] == 0){
            current_serial[position/8] |= (1) << (position&7);  
            write_bit(1);
         }
         else if ( unresolved_paths[idx] == 0 && unresolved_paths[idx+1] ==0 ) { //DO NOTIHING
            current_serial[position/8] |= (0) << (position&7);  
            write_bit(0);
         } else if(unresolved_paths[idx] == 2) {
            current_serial[position/8] |= (0) << (position&7);  
            write_bit(0);
            unresolved_paths[idx] = 0;

            unresolved_paths[idx+1] = 2;
         }
         *unhandled_index = ++idx;

         break;
      default:
         // HAL_Delay(100000000); //TODO HANDLE ERROR
   }
}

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
   printf("print_start \r\n");
   int has_unresolved_path = 1;
   uint8_t unresolved_paths[EIGHT_BYTE] = {};
   for (int i = 0; i < EIGHT_BYTE; i++) {
      unresolved_paths[i] = 2; //TWO MEANS not handled yet, 1 TODO, 0 DONE 
   }
   while (has_unresolved_path) {
      uint8_t unhandled_index = 0;
      has_unresolved_path = 0;
      uint8_t current_serial[BYTE] = {};
      reset();
      write_byte(CMD_SEARCH_ROM);

      for(int i = 0; i < EIGHT_BYTE; i++){
         search_for_serial(i,current_serial,unresolved_paths, &unhandled_index);
      }
      for(int i = 0; i < BYTE; i++){
         printf("%x", current_serial[i]);
      }
                     printf("\r\n");

      has_unresolved_path = 0;
      printf("%d \r\n", unhandled_index);

      for(int i = 0; i < EIGHT_BYTE; i++){
         
         if (unresolved_paths[i] == 0) {
            has_unresolved_path = 1;
         }
         printf("%d ", unresolved_paths[i]);

      }

         printf("\r\n");
         HAL_Delay(1000);
   }

      // write_bit(0);
      // reset();

      // write_byte(CMD_SEARCH_ROM);
      // write_bit(1);
      // printf("%x\r\n",read_bit());
      // reset();

      // write_byte(CMD_SEARCH_ROM);
      // write_bit(1);
      // printf("%x\r\n",read_bit());

   while (1) {




      // uint8_t buf[8] = {};
      // read_bytes(buf, sizeof(buf) / sizeof(*buf));
      // for(int i = 0; i < 8; i++){
      //    printf("%02X ", buf[i]);
      // }
      // printf("\r\n");
      // validate_crc(buf);
      // for(int i = 0; i < 4; i++)
      // {
      //    printf("%d. ", i + 1);

      //    uint8_t scratchpad[9] = {};
      //    read_temp(roms[i], scratchpad);
      //    for(int i = 0; i < 9; i++){
      //       printf("%02X ", scratchpad[i]);
      //    }
         
      //    int16_t temp = scratchpad[0] | (scratchpad[1] << 8);
      //    double t_celsius = temp / 16.0;
      //    printf("Temp = %.02f *C\r\n", t_celsius);
      // }

      HAL_Delay(POLL_DELAY);
   }
}

// EOF
