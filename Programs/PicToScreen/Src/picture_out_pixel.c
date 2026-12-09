/**
 ******************************************************************************
 * @file    picture_out.c
 * @author  Xuan Hoang Duy Trinh, Georg Schümann
 * @brief   Ausgabe einzelner Pixel und Bildzeilen auf dem LCD
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "picture_out.h"

#define LCD_WIDTH 480
#define LCD_HEIGHT 320
void picture_out_pixel(int pos_x, int pos_y, uint16_t color) { // NOLINT
   Coordinate crd;

   if ((pos_x < 0) || (pos_x >= LCD_WIDTH) || (pos_y < 0) ||
       (pos_y >= LCD_HEIGHT)) {
      return;
   }
   crd.x = (uint16_t)pos_x;
   crd.y = (uint16_t)pos_y;
   GUI_drawPoint(crd, color, DOT_PIXEL_1X1, DOT_FILL_AROUND);
}
void picture_out_row(int pos_y, uint16_t row[]) {
   Coordinate crd;

   if ((pos_y < 0) || (pos_y >= LCD_HEIGHT)) {
      return;
   }
   crd.x = 0;
   crd.y = (uint16_t)pos_y;
   GUI_WriteLine(crd, LCD_WIDTH, row);
}