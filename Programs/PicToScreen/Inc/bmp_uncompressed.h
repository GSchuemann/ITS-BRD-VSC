#ifndef BMP_UNCOMPRESSED_H
#define BMP_UNCOMPRESSED_H
#include "BMP_types.h"
/*
 ****************************************************************************************
 *  @brief      Decodes and draws an uncompressed 8-bit BMP image.
 *
 *  @param      info_hdr_p  Pointer to the bitmap information header.
 *
 *  @return     Status code indicating success or an error.
 ****************************************************************************************
 */
extern int bmp_uncompressed_draw(const BITMAPINFOHEADER *info_hdr_p);

#endif
