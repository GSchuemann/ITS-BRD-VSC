#ifndef PIXELDATA_H
#define PIXELDATA_H
#include "BMP_types.h"
/*
 ****************************************************************************************
 *  @brief      Skips the gap between the bitmap headers and the pixel data.
 *
 *  @param      file_hdr_p  Pointer to the bitmap file header.
 *  @param      info_hdr_p  Pointer to the bitmap information header.
 *
 *  @return     Status code indicating success or an error.
 ****************************************************************************************
 */
extern int pixeldata_skip_gap(const BITMAPFILEHEADER *file_hdr_p,
                              const BITMAPINFOHEADER *info_hdr_p);

#endif
