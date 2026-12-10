#include "onewire_tree_search.h"
#include "mydelay.h"
#include "onewire.h"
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
   }
   return 0;
}
// NOLINTBEGIN
static int search_for_serial(int position, uint8_t *current_serial,
                             uint8_t unresolved_paths[],
                             uint8_t *unhandled_index) {
// NOLINTEND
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
      if (unresolved_paths[idx] == WRITTEN_0 &&
          unresolved_paths[idx + 1] == NO_ACTION_YET) {
         current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
         write_bit(1);
         unresolved_paths[idx] = WRITTEN_1;
      } else if (unresolved_paths[idx] == WRITTEN_0 &&
                 unresolved_paths[idx + 1] == WRITTEN_1) {
         current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
         write_bit(1);
         unresolved_paths[idx] = WRITTEN_1;
         unresolved_paths[idx + 1] = NO_ACTION_YET;
      } else if (unresolved_paths[idx] == WRITTEN_1 &&
                 has_unresolved_future_branch(unresolved_paths, idx)) {
         current_serial[position / BYTE] |= 1 << (position & FAST_MOD8);
         write_bit(1);
      } else if (unresolved_paths[idx] == WRITTEN_0 &&
                 unresolved_paths[idx + 1] == WRITTEN_0) { // DO NOTIHING
         current_serial[position / BYTE] |= 0 << (position & FAST_MOD8);
         write_bit(0);
      } else if (unresolved_paths[idx] == NO_ACTION_YET) {
         current_serial[position / BYTE] |= 0 << (position & FAST_MOD8);
         write_bit(0);
         unresolved_paths[idx] = WRITTEN_0;
         unresolved_paths[idx + 1] = NO_ACTION_YET;
      }
      *unhandled_index = ++idx;
      break;
   default:
      return -1; // TODO Actual Error handling this is a placeholder
   }
   return 0;
}

void free_temp_sensor_nodes(TempSensorNode **temp_sensors) {
   while (temp_sensors[0] != NULL) {
      TempSensorNode *temp_sensor_node = temp_sensors[0];
      temp_sensors[0] = temp_sensor_node->next;
      free(temp_sensor_node);
   }
}

int begin_tree_search(TempSensorNode **temp_sensors) {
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
      reset();
      write_byte(CMD_SEARCH_ROM);
      for (int i = 0; i < EIGHT_BYTE; i++) {
         search_for_serial(i, current_serial, unresolved_paths,
                           &unhandled_index); // Todo check Return value
      }
      int error = validate_crc(current_serial, BYTE);
      if (error) {
         return error;
      }
      temp_sensor = malloc(sizeof(TempSensorNode));
      if (temp_sensor == NULL) {
         return 1;
      }
      for (int i = 0; i < BYTE; i++) {
         temp_sensor->rom[i] = current_serial[i];
      }
      temp_sensor->has_info_line_printed = 0;
      temp_sensor->next = temp_sensors[0];
      temp_sensors[0] = temp_sensor;

      has_unresolved_path = 0;
      for (int i = 0; i < EIGHT_BYTE; i++) {
         if (unresolved_paths[i] == 0) {
            has_unresolved_path = 1;
         }
      }
   }
   return 0;
}