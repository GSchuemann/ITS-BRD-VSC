/**
 ******************************************************************************
 * @file    bmp_rle8.c
 * @author  Xuan Hoang Duy Trinh, Georg Schümann
 * @brief   Dekodieren und Ausgeben von BMP-Bildern im RLE8-Format
 *          mit Anpassung an die Ausgabegröße
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "bmp_rle8.h"
#include "errorhandler.h"
#include "input.h"
#include "palette.h"
#include "picture_out.h"
#include <stdint.h>
#include <stdio.h>

#define BITS_PER_PIXEL 8
#define ESC_END_OF_LINE 0
#define ESC_END_OF_BITMAP 1
#define ESC_DELTA 2
#define ODD_RUN_PADDING 2
#define WIDTH 480
#define HEIGHT 320
#define MAX_COMPRESSION 13
#define RED_SHIFT 11
#define GREEN_SHIFT 5
#define RED_MASK 0x1FU
#define GREEN_MASK 0x3FU
#define BLUE_MASK 0x1FU

static int read_byte(int *value_p) {
   int value = nxt_chr();

   CHECK_OR_RETURN(EOF != value, READ_ERR);
   *value_p = value;
   return EOK;
}

static uint16_t pixel_row[WIDTH] = {};
static uint16_t uncompressed_pixel_row[MAX_COMPRESSION * WIDTH] = {};
static uint16_t uncompressed_rows[MAX_COMPRESSION][WIDTH] = {};

static int put_pixel(int x, int index, int compressed) {
   uint16_t color;

   RETURN_ON_ERROR(palette_get_color((uint8_t)index, &color));
   if (compressed) {
      uncompressed_pixel_row[x] = color;
   } else if (x < WIDTH) {
      pixel_row[x] = color;
   }
   return EOK;
}

static int draw_run(int x, int count, int index, const BITMAPINFOHEADER *info_hdr_p, int compressed) {
   int width = (int)info_hdr_p->biWidth;

   CHECK_OR_RETURN((x + count <= width), FORMAT_ERR);
   for (int i = 0; i < count; i++) {
      RETURN_ON_ERROR(put_pixel(x + i, index, compressed));
   }
   return EOK;
}

static int draw_absolute(int x, int count, const BITMAPINFOHEADER *info_hdr_p, int compressed) {
   int width = (int)info_hdr_p->biWidth;
   int index;

   CHECK_OR_RETURN((x + count <= width), FORMAT_ERR);
   for (int i = 0; i < count; i++) {
      RETURN_ON_ERROR(read_byte(&index));
      RETURN_ON_ERROR(put_pixel(x + i, index, compressed));
   }
   if (0 != (count % ODD_RUN_PADDING)) {
      RETURN_ON_ERROR(read_byte(&index));
   }
   return EOK;
}

static uint16_t mean_color(uint32_t sum_r, uint32_t sum_g, uint32_t sum_b, uint32_t n) {
   return (uint16_t)(((sum_r / n) << RED_SHIFT) | ((sum_g / n) << GREEN_SHIFT) | (sum_b / n));
}

static void compress_row(int radius, int length, int row) {
   uint16_t *dst = uncompressed_rows[row % radius];
   int out_x = 0;

   for (int x = 0; x < length; x += radius) {
      int n = length - x;
      uint32_t sum_r = 0;
      uint32_t sum_g = 0;
      uint32_t sum_b = 0;

      if (n > radius) {
         n = radius;
      }
      for (int i = 0; i < n; i++) {
         uint32_t c = uncompressed_pixel_row[x + i];

         sum_r += (c >> RED_SHIFT) & RED_MASK;
         sum_g += (c >> GREEN_SHIFT) & GREEN_MASK;
         sum_b += c & BLUE_MASK;
      }
      dst[out_x] = mean_color(sum_r, sum_g, sum_b, (uint32_t)n);
      out_x++;
   }
   for (; out_x < WIDTH; out_x++) {
      dst[out_x] = 0x0000;
   }
}

static void compress_y(int rows) {
   for (int x = 0; x < WIDTH; x++) {
      uint32_t sum_r = 0;
      uint32_t sum_g = 0;
      uint32_t sum_b = 0;

      for (int y = 0; y < rows; y++) {
         uint32_t c = uncompressed_rows[y][x];

         sum_r += (c >> RED_SHIFT) & RED_MASK;
         sum_g += (c >> GREEN_SHIFT) & GREEN_MASK;
         sum_b += c & BLUE_MASK;
      }
      pixel_row[x] = mean_color(sum_r, sum_g, sum_b, (uint32_t)rows);
   }
}

static int finish_row(int width, int height, int factor, int *row_p, int *out_y_p) {
   CHECK_OR_RETURN(*row_p < height, FORMAT_ERR);
   if (1 == factor) {
      picture_out_row(*out_y_p, pixel_row);
      (*out_y_p)--;
      for (int i = 0; i < width; i++) {
         pixel_row[i] = 0;
      }
   } else {
      compress_row(factor, width, *row_p);
      for (int i = 0; i < width; i++) {
         uncompressed_pixel_row[i] = 0;
      }
      if ((*row_p % factor) == (factor - 1)) {
         compress_y(factor);
         picture_out_row(*out_y_p, pixel_row);
         (*out_y_p)--;
      }
   }
   (*row_p)++;
   return EOK;
}

int bmp_rle8_draw(const BITMAPINFOHEADER *info_hdr_p) {
   CHECK_OR_RETURN((BITS_PER_PIXEL == info_hdr_p->biBitCount) && (BI_RLE8 == info_hdr_p->biCompression),
                   UNSUPPORTED_FORMAT_ERR);

   int width = (int)info_hdr_p->biWidth;
   int height = (int)info_hdr_p->biHeight;

   CHECK_OR_RETURN((width <= (MAX_COMPRESSION * WIDTH)) && (height <= (MAX_COMPRESSION * HEIGHT)), IMG_SIZE_ERR);

   int diff_x = (width + WIDTH - 1) / WIDTH;
   int diff_y = (height + HEIGHT - 1) / HEIGHT;
   int compression_faktor = diff_x > diff_y ? diff_x : diff_y;
   int row_print_pos = ((height + compression_faktor - 1) / compression_faktor) - 1;
   int x = 0;
   int row = 0;
   int count;
   int value;
   int delta_x;
   int delta_y;

   for (int i = 0; i < WIDTH; i++) {
      pixel_row[i] = 0;
   }
   for (int i = 0; i < (MAX_COMPRESSION * WIDTH); i++) {
      uncompressed_pixel_row[i] = 0;
   }

   while(1) {
      RETURN_ON_ERROR(read_byte(&count));
      RETURN_ON_ERROR(read_byte(&value));
      if (0 != count) {
         RETURN_ON_ERROR(draw_run(x, count, value, info_hdr_p, compression_faktor != 1 ? 1 : 0));
         x += count;
      } else {
         switch (value) {
         case ESC_END_OF_LINE:
            CHECK_OR_RETURN(x == width, FORMAT_ERR);
            RETURN_ON_ERROR(finish_row(width, height, compression_faktor, &row, &row_print_pos));
            x = 0;
            break;
         case ESC_END_OF_BITMAP:
            if (0 != x) {
               RETURN_ON_ERROR(finish_row(width, height, compression_faktor, &row, &row_print_pos));
            }
            if ((compression_faktor != 1) && (0 != (row % compression_faktor))) {
               compress_y(row % compression_faktor);
               picture_out_row(row_print_pos, pixel_row);
            }
            return EOK;
         case ESC_DELTA:
            RETURN_ON_ERROR(read_byte(&delta_x));
            RETURN_ON_ERROR(read_byte(&delta_y));
            x += delta_x;
            CHECK_OR_RETURN(x <= width, FORMAT_ERR);
            for (int i = 0; i < delta_y; i++) {
               RETURN_ON_ERROR(finish_row(width, height, compression_faktor, &row, &row_print_pos));
            }
            break;
         default:
            RETURN_ON_ERROR(draw_absolute(x, value, info_hdr_p, compression_faktor != 1 ? 1 : 0));
            x += value;
         }
      }
   }
}