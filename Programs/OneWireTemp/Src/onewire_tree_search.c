/**
 ******************************************************************************
 * @file    onewire_tree_search.c
 * @author  Georg Schümann, Xuan Hoang Duy Trinh
 * @brief   Durchsucht den OneWire-Bus nach Sensoren und speichert sie in einer Liste.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "onewire_tree_search.h"
#include "ow_delay.h"
#include "onewire.h"
#include "ow_status.h"
#include <stdint.h>
#include <stdlib.h>
#define FAST_MOD8 7

enum TreeDiversionStatus {
   WRITTEN_0,
   WRITTEN_1,
   NO_ACTION_YET,
};


static int has_unresolved_future_branch(const uint8_t unresolved_paths[],
                                        uint8_t unhandled_index) {
   for (int i = unhandled_index + 1; i < EIGHT_BYTE; ++i) {
      if (unresolved_paths[i] == WRITTEN_0) {
         return 1;
      }
      if(unresolved_paths[i] == NO_ACTION_YET) {
         return 0;
      }
   }
   return 0;
}
// NOLINTBEGIN (bugprone-easily-swappable-parameters)
static OwStatus search_for_serial(int position, uint8_t *current_serial,
                             uint8_t unresolved_paths[],
                             uint8_t *unhandled_index) {
// NOLINTEND (bugprone-easily-swappable-parameters)
   uint8_t idx = *unhandled_index;

   switch ((read_bit() << 1) | read_bit()) {
   case 2:
      current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
      write_bit(1);
      break;
   case 1:
      current_serial[position / BYTE] |= 0 << (position & FAST_MOD8);
      write_bit(0);
      break;
   case 0:
      if(unresolved_paths[idx]  == WRITTEN_0) {
         if(has_unresolved_future_branch(unresolved_paths, idx)) {
            current_serial[position / BYTE] |= 0 << (position & FAST_MOD8);
            write_bit(0);
         } else {
            current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
            unresolved_paths[idx] = WRITTEN_1;
            write_bit(1);
            for(int i = idx +1; i < EIGHT_BYTE; ++i){ //Opens a new branch. Set all future Bytes to default values (undiscovered)
               unresolved_paths[i] = NO_ACTION_YET;
            }
         } 
      } else if (unresolved_paths[idx] == WRITTEN_1) {
         current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
         write_bit(1);
      } else {
         current_serial[position / BYTE] |= 0 << (position & FAST_MOD8);
         unresolved_paths[idx] = WRITTEN_0;
         write_bit(0);
      };
      *unhandled_index = ++idx;
      break;
   default:
      return OW_INVALID_SEARCH_RESP;
   }
   return OW_OK;
}

void free_temp_sensor_nodes(TempSensorNode **temp_sensors) {
   while (temp_sensors[0] != NULL) {
      TempSensorNode *temp_sensor_node = temp_sensors[0];
      temp_sensors[0] = temp_sensor_node->next;
      free(temp_sensor_node);
   }
}

OwStatus begin_tree_search(TempSensorNode **temp_sensors) {
   int has_unresolved_path = 1;
   uint8_t unresolved_paths[EIGHT_BYTE + 1] = {};
   for (int i = 0; i < (EIGHT_BYTE + 1); i++) {
      unresolved_paths[i] =
          NO_ACTION_YET; // TWO MEANS not handled yet, 1 TODO, 0 DONE
   }
   while (has_unresolved_path) {
      TempSensorNode *temp_sensor;
      uint8_t unhandled_index = 0;
      uint8_t current_serial[BYTE] = {};
      uint8_t reset_response = reset();
      if (reset_response != 0) {
         return OW_NO_TEM_SENSORS;
      }
      write_byte(CMD_SEARCH_ROM);
      for (int i = 0; i < EIGHT_BYTE; i++) {
         OwStatus status = search_for_serial(i, current_serial, unresolved_paths,
                           &unhandled_index);
         if(status != OW_OK){
            return status;
         }
      }
      int error = validate_crc(current_serial, BYTE);
      if (error) {
         return error;
      }
      temp_sensor = malloc(sizeof(TempSensorNode));
      if (temp_sensor == NULL) {
         return OW_MALLFOC_FAILURE;
      }
      for (int i = 0; i < BYTE; i++) {
         temp_sensor->rom[i] = current_serial[i];
      }
      temp_sensor->has_info_line_printed = 0;
      temp_sensor->next = temp_sensors[0];
      temp_sensors[0] = temp_sensor;

      has_unresolved_path = 0;
      for (int i = 0; i < EIGHT_BYTE; i++) {
         if (unresolved_paths[i] == WRITTEN_0) {
            has_unresolved_path = 1;
         }
      }
   }
   return OW_OK;
}