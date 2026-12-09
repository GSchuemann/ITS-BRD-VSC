#ifndef BMP_RLE8_H
#define BMP_RLE8_H
#include "BMP_types.h"
/*
 ****************************************************************************************
 *  @brief      Decodes and draws an 8-bit RLE-compressed BMP image.
 *
 *  @param      info_hdr_p  Pointer to the bitmap information header.
 *
 *  @return     Status code indicating success or an error.
 ****************************************************************************************
 */
extern int bmp_rle8_draw(const BITMAPINFOHEADER *info_hdr_p);

#endif
