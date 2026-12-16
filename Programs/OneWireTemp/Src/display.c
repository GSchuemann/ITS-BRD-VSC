/**
 ******************************************************************************
 * @file    display.c
 * @author  Georg Schümann, Xuan Hoang Duy Trinh 
 * @brief   Displayausgabe von Temperatur, Sensor und Fehlermeldung.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "LCD_GUI.h"
#include "lcd.h"
#include "onewire.h"
#include "ow_delay.h"
#include "ow_status.h"
#include <stdio.h>


#define TEMP_X_POS 30
#define PDROM_X_POS 10
#define SENSOR_X_POS 0
#define DS18B20_IDENTIFIER 0x28
#define DS18S20_IDENTIFIER 0x10
#define SERIAL_LENGTH_IN_BYTES 6
#define BASE_TEN_NUMBERS 10
#define NIBBLE 0x0F
#define FIVE_SECONDS_IN_MS 5000

static char convert_to_ascii(uint8_t byte) {
   int nibble = byte & NIBBLE;
   if (nibble < BASE_TEN_NUMBERS) {
      return nibble + '0';
   }
   return (nibble - BASE_TEN_NUMBERS) + 'A';
}

void print_temp_on_display(const uint8_t *scratchpad,
                                  TempSensorNode *temp_sensor,
                                  const uint8_t ROW_NUMBER) {
   int16_t temp = (int16_t)(scratchpad[0] | (scratchpad[1] << BYTE));
   double t_celsius =
       temp / DS18B20_TEMP_DIVIDER; 
   if (temp_sensor->has_info_line_printed != 1) {
      temp_sensor->has_info_line_printed = 1;
      lcdGotoXY(SENSOR_X_POS, ROW_NUMBER);
      if (temp_sensor->rom[0] == DS18B20_IDENTIFIER) {
         lcdPrintS("DS18B20");
      } else if (temp_sensor->rom[0] == DS18S20_IDENTIFIER) {
         lcdPrintS("DS18S20");
      }
      lcdGotoXY(PDROM_X_POS, ROW_NUMBER);
      char buf[(SERIAL_LENGTH_IN_BYTES * 2) + 1] = {};
      for (int i = 1; i < BYTE - 1; i++) {
         int buf_idx = (i - 1) * 2;
         buf[buf_idx + 1] = convert_to_ascii(temp_sensor->rom[i]);
         buf[buf_idx] = convert_to_ascii((temp_sensor->rom[i] >> 4));
      }
      buf[SERIAL_LENGTH_IN_BYTES * 2] = '\0';
      lcdPrintS(buf);
   }
   char buf[EIGHT_BYTE] = {};
   snprintf(buf, sizeof(buf), "%.02f", t_celsius);
   lcdGotoXY(TEMP_X_POS, ROW_NUMBER);
   lcdPrintS(buf);
}

void set_up_screen() {
   GUI_clear(WHITE);
   lcdGotoXY(SENSOR_X_POS, 0);
   lcdPrintS("Sensor");
   lcdGotoXY(PDROM_X_POS, 0);
   lcdPrintS("Serial");
   lcdGotoXY(TEMP_X_POS, 0);
   lcdPrintS("Temp. [C]");
}

void print_error(OwStatus error){
    GUI_clear(WHITE);
    lcdGotoXY(0, 0);
    switch (error) {
        case OW_CRC_INVALID:
            lcdPrintS("CRC Validierung Fehlgeschlagen! "
                    "Suche wird in 5 Sek. neu gestartet.");
            break;
        case OW_NO_TEM_SENSORS:
            lcdPrintS("Es wurden keine Sensoren gefunden! "
                    "Suche wird in 5 Sek. neu gestartet.");
            break;
        case OW_INVALID_SEARCH_RESP: 
            lcdPrintS("Invalide Rückmeldung in der Tree search!"
                            "Suche wird in 5 Sek. neu gestartet.");
            break;
        case OW_MALLFOC_FAILURE:
            lcdPrintS("Es konnte kein Speicher für die Temperatur Sensoren allokiert werden! "
                            "Suche wird in 5 Sek. neu gestartet.");
            break;
        default:
            lcdPrintS("Es ist ein Fehler aufgetreten! "
                        "Suche wird in 5 Sek. neu gestartet.");
            break;
    }
    delay_ms(FIVE_SECONDS_IN_MS);
    set_up_screen();
}