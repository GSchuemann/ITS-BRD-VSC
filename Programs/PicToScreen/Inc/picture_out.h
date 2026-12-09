#ifndef PICTURE_OUT_H
#define PICTURE_OUT_H
#include <stdint.h>
/*
 ****************************************************************************************
 *  @brief      Draws a pixel at the specified coordinates.
 *
 *  @param      x      Horizontal coordinate.
 *  @param      y      Vertical coordinate.
 *  @param      color  RGB565 color value.
 *
 *  @return     void
 ****************************************************************************************
 */
extern void picture_out_pixel(int pos_x, int pos_y, uint16_t color);

/*
 ****************************************************************************************
 *  @brief      Draws a row of pixels at the specified vertical coordinate.
 *
 *  @param      y    Vertical coordinate of the row.
 *  @param      row  Array containing the row's pixel colors.
 *
 *  @return     void
 ****************************************************************************************
 */
void picture_out_row(int pos_y, uint16_t row[]);

#endif