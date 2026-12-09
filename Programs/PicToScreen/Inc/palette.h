#ifndef PALETTE_H
#define PALETTE_H
#include "BMP_types.h"
/*
 ****************************************************************************************
 *  @brief      Returns the number of entries in the bitmap palette.
 *
 *  @param      info_hdr_p  Pointer to the bitmap information header.
 *
 *  @return     Number of palette entries, or an error code.
 ****************************************************************************************
 */
extern int palette_entry_count(const BITMAPINFOHEADER *info_hdr_p);

/*
 ****************************************************************************************
 *  @brief      Reads the bitmap palette.
 *
 *  @param      info_hdr_p  Pointer to the bitmap information header.
 *
 *  @return     Status code indicating success or an error.
 ****************************************************************************************
 */
extern int palette_read(const BITMAPINFOHEADER *info_hdr_p);

/*
 ****************************************************************************************
 *  @brief      Gets the color associated with a palette index.
 *
 *  @param      index    Index of the palette entry.
 *  @param      color_p  Pointer to the variable that receives the color.
 *
 *  @return     Status code indicating success or an error.
 ****************************************************************************************
 */
extern int palette_get_color(uint8_t index, uint16_t *color_p);

#endif
