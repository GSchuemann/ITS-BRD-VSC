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
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "errorhandler.h"
#include "input.h"
#include "palette.h"
#include "picture_out.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define BITS_PER_PIXEL 8
#define ESC_END_OF_LINE 0
#define ESC_END_OF_BITMAP 1
#define ESC_DELTA 2
#define ODD_RUN_PADDING 2
#define WIDTH LCD_WIDTH
#define HEIGHT LCD_HEIGHT
#define MAX_COMPRESSION 13
#define RED_SHIFT 11
#define GREEN_SHIFT 5
#define RED_MASK 0x1FU
#define GREEN_MASK 0x3FU
#define BLUE_MASK 0x1FU

typedef struct {
   int width;
   int height;
   int compression_faktor;
   int row_print_pos;
   int x;
   int row;
   bool finished;
} RleState;

static int read_byte(int *value_p) {
   int value = nxt_chr();

   CHECK_OR_RETURN(EOF != value, READ_ERR);
   *value_p = value;
   return EOK;
}

static uint16_t pixel_row[WIDTH] = {};
static uint16_t uncompressed_pixel_row[MAX_COMPRESSION * WIDTH] = {};
static uint16_t uncompressed_rows[MAX_COMPRESSION][WIDTH] = {};

static int put_pixel(int pos_x, int index, int compressed) { // NOLINT
   uint16_t color;

   RETURN_ON_ERROR(palette_get_color((uint8_t)index, &color));
   if (compressed) {
      uncompressed_pixel_row[pos_x] = color;
   } else if (pos_x < WIDTH) {
      pixel_row[pos_x] = color;
   }
   return EOK;
}
// NOLINTBEGIN
static int draw_run(int pos_x, int count, int index,
                    const BITMAPINFOHEADER *info_hdr_p,
                    int compressed) {
// NOLINTEND
   int width = (int)info_hdr_p->biWidth;

   CHECK_OR_RETURN((pos_x + count <= width), FORMAT_ERR);
   for (int i = 0; i < count; i++) {
      RETURN_ON_ERROR(put_pixel(pos_x + i, index, compressed));
   }
   return EOK;
}

static int draw_absolute(int pos_x, int count,
                         const BITMAPINFOHEADER *info_hdr_p, int compressed) {
   int width = (int)info_hdr_p->biWidth;
   int index;

   CHECK_OR_RETURN((pos_x + count <= width), FORMAT_ERR);
   for (int i = 0; i < count; i++) {
      RETURN_ON_ERROR(read_byte(&index));
      RETURN_ON_ERROR(put_pixel(pos_x + i, index, compressed));
   }
   if (0 != (count % ODD_RUN_PADDING)) {
      RETURN_ON_ERROR(read_byte(&index));
   }
   return EOK;
}

static uint16_t mean_color(uint32_t sum_r, uint32_t sum_g, uint32_t sum_b,
                           uint32_t n) {
   return (uint16_t)(((sum_r / n) << RED_SHIFT) | ((sum_g / n) << GREEN_SHIFT) |
                     (sum_b / n));
}

static void compress_row(int radius, int length, int row) { // NOLINT
   uint16_t *dst = uncompressed_rows[row % radius];
   int out_x = 0;

   for (int pos_x = 0; pos_x < length; pos_x += radius) {
      int num = length - pos_x;
      uint32_t sum_r = 0;
      uint32_t sum_g = 0;
      uint32_t sum_b = 0;

      if (num > radius) {
         num = radius;
      }
      for (int i = 0; i < num; i++) {
         uint32_t color = uncompressed_pixel_row[pos_x + i];

         sum_r += (color >> RED_SHIFT) & RED_MASK;
         sum_g += (color >> GREEN_SHIFT) & GREEN_MASK;
         sum_b += color & BLUE_MASK;
      }
      dst[out_x] = mean_color(sum_r, sum_g, sum_b, (uint32_t)num);
      out_x++;
   }
   for (; out_x < WIDTH; out_x++) {
      dst[out_x] = BLACK;
   }
}

static void compress_y(int rows) {
   for (int pos_x = 0; pos_x < WIDTH; pos_x++) {
      uint32_t sum_r = 0;
      uint32_t sum_g = 0;
      uint32_t sum_b = 0;

      for (int pos_y = 0; pos_y < rows; pos_y++) {
         uint32_t color = uncompressed_rows[pos_y][pos_x];

         sum_r += (color >> RED_SHIFT) & RED_MASK;
         sum_g += (color >> GREEN_SHIFT) & GREEN_MASK;
         sum_b += color & BLUE_MASK;
      }
      pixel_row[pos_x] = mean_color(sum_r, sum_g, sum_b, (uint32_t)rows);
   }
}
// NOLINTBEGIN
static int finish_row(int width, int height, int factor, int *row_p,
                      int *out_y_p) { // NOLINTEND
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

static int finish_current_row(RleState *state_p) {
   return finish_row(state_p->width, state_p->height,
                     state_p->compression_faktor, &state_p->row,
                     &state_p->row_print_pos);
}

static int end_of_line(RleState *state_p) {
   CHECK_OR_RETURN(state_p->x == state_p->width, FORMAT_ERR);
   RETURN_ON_ERROR(finish_current_row(state_p));
   state_p->x = 0;
   return EOK;
}

static int end_of_bitmap(RleState *state_p) {
   if (0 != state_p->x) {
      RETURN_ON_ERROR(finish_current_row(state_p));
   }
   if ((state_p->compression_faktor != 1) &&
       (0 != (state_p->row % state_p->compression_faktor))) {
      compress_y(state_p->row % state_p->compression_faktor);
      picture_out_row(state_p->row_print_pos, pixel_row);
   }
   state_p->finished = true;
   return EOK;
}

static int delta(RleState *state_p) {
   int delta_x;
   int delta_y;

   RETURN_ON_ERROR(read_byte(&delta_x));
   RETURN_ON_ERROR(read_byte(&delta_y));
   state_p->x += delta_x;
   CHECK_OR_RETURN(state_p->x <= state_p->width, FORMAT_ERR);
   for (int i = 0; i < delta_y; i++) {
      RETURN_ON_ERROR(finish_current_row(state_p));
   }
   return EOK;
}

static int decode_step(const BITMAPINFOHEADER *info_hdr_p, RleState *state_p) {
   int count;
   int value;
   int compressed = (state_p->compression_faktor != 1) ? 1 : 0;

   RETURN_ON_ERROR(read_byte(&count));
   RETURN_ON_ERROR(read_byte(&value));
   if (0 != count) {
      RETURN_ON_ERROR(
          draw_run(state_p->x, count, value, info_hdr_p, compressed));
      state_p->x += count;
      return EOK;
   }
   switch (value) {
   case ESC_END_OF_LINE:
      return end_of_line(state_p);
   case ESC_END_OF_BITMAP:
      return end_of_bitmap(state_p);
   case ESC_DELTA:
      return delta(state_p);
   default:
      RETURN_ON_ERROR(draw_absolute(state_p->x, value, info_hdr_p, compressed));
      state_p->x += value;
      return EOK;
   }
}

static int init_state(const BITMAPINFOHEADER *info_hdr_p, RleState *state_p) {
   CHECK_OR_RETURN((BITS_PER_PIXEL == info_hdr_p->biBitCount) &&
                       (BI_RLE8 == info_hdr_p->biCompression),
                   UNSUPPORTED_FORMAT_ERR);

   state_p->width = (int)info_hdr_p->biWidth;
   state_p->height = (int)info_hdr_p->biHeight;

   CHECK_OR_RETURN((state_p->width <= (MAX_COMPRESSION * WIDTH)) &&
                       (state_p->height <= (MAX_COMPRESSION * HEIGHT)),
                   IMG_SIZE_ERR);

   int diff_x = (state_p->width + WIDTH - 1) / WIDTH;
   int diff_y = (state_p->height + HEIGHT - 1) / HEIGHT;

   state_p->compression_faktor = diff_x > diff_y ? diff_x : diff_y;
   state_p->row_print_pos =
       ((state_p->height + state_p->compression_faktor - 1) /
        state_p->compression_faktor) -
       1;
   state_p->x = 0;
   state_p->row = 0;
   state_p->finished = false;

   for (int i = 0; i < WIDTH; i++) {
      pixel_row[i] = 0;
   }
   for (int i = 0; i < (MAX_COMPRESSION * WIDTH); i++) {
      uncompressed_pixel_row[i] = 0;
   }
   return EOK;
}

int bmp_rle8_draw(const BITMAPINFOHEADER *info_hdr_p) {
   RleState state;

   RETURN_ON_ERROR(init_state(info_hdr_p, &state));
   while (!state.finished) {
      RETURN_ON_ERROR(decode_step(info_hdr_p, &state));
   }
   return EOK;
}