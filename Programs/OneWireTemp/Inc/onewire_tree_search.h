#ifndef onewire_tree_search_h
#define onewire_tree_search_h
#include "onewire.h"
int begin_tree_search(TempSensorNode **temp_sensors);
void free_temp_sensor_nodes(TempSensorNode **temp_sensors);

#endif