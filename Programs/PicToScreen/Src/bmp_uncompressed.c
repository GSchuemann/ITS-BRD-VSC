/**
 ******************************************************************************
 * @file    bmp_uncompressed.c
 * @author  Xuan Hoang Duy Trinh, Georg Schümann
 * @brief   Dekodieren und Ausgeben unkomprimierter 8-Bit-BMP-Bilder
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "bmp_uncompressed.h"
#include "errorhandler.h"
#include "input.h"
#include "palette.h"
#include "picture_out.h"
#include <stdio.h>
#define BITS_PER_PIXEL 8
#define ROW_ALIGN_BITS 32
#define ROW_ALIGN_BYTES 4

static int skip_bytes(int count) {
   for (int i = 0; i < count; i++) {
      CHECK_OR_RETURN(EOF != nxt_chr(), READ_ERR);
   }
   return EOK;
}

static int draw_row(const BITMAPINFOHEADER *info_hdr_p, int pos_y) {
   int width = (int)info_hdr_p->biWidth;
   uint16_t color;

   for (int pos_x = 0; pos_x < width; pos_x++) {
      int index = nxt_chr();
      CHECK_OR_RETURN(EOF != index, READ_ERR);
      RETURN_ON_ERROR(palette_get_color((uint8_t)index, &color));
      picture_out_pixel(pos_x, pos_y, color);
   }
   return EOK;
}

int bmp_uncompressed_draw(const BITMAPINFOHEADER *info_hdr_p) {
   CHECK_OR_RETURN((BITS_PER_PIXEL == info_hdr_p->biBitCount) &&
                       (BI_RGB == info_hdr_p->biCompression),
                   UNSUPPORTED_FORMAT_ERR);

   int width = (int)info_hdr_p->biWidth;
   int height = (int)info_hdr_p->biHeight;
   int row_bytes =
       (((width * BITS_PER_PIXEL) + (ROW_ALIGN_BITS - 1)) / ROW_ALIGN_BITS) *
       ROW_ALIGN_BYTES;
   int padding = row_bytes - width;

   for (int row = 0; row < height; row++) {
      RETURN_ON_ERROR(draw_row(info_hdr_p, height - 1 - row));
      RETURN_ON_ERROR(skip_bytes(padding));
   }
   return EOK;
}