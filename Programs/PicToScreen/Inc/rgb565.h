#ifndef RGB565_H
#define RGB565_H
#include <stdint.h>
/*
 ****************************************************************************************
 *  @brief      Converts RGB color components to an RGB565 color value.
 *
 *  @param      red    Red component.
 *  @param      green  Green component.
 *  @param      blue   Blue component.
 *
 *  @return     Color value in RGB565 format.
 ****************************************************************************************
 */
extern uint16_t rgb_to_rgb565(uint8_t red, uint8_t green, uint8_t blue);

#endif
