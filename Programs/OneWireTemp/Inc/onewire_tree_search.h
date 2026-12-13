#ifndef onewire_tree_search_h
#define onewire_tree_search_h
#include "onewire.h"
#include "ow_status.h"
/**
 ****************************************************************************************
 *  @brief      Searches for connected onewire sensors
 * *
 *  @param      address where the connected onewire sensors will be stored as linked list
 **
 *  @return     int is 0 if no error and 1 if an error occured. Possible errors are Malloc not possible or Temp Sensors return invalid data, during search
 ****************************************************************************************/
OwStatus begin_tree_search(TempSensorNode **temp_sensors);
/**
 ****************************************************************************************
 *  @brief      Frees the memory of the temp Sensor linked list
 * *
 *  @param      address of the first temp_Sensors
 **
 *  @return     void
 ****************************************************************************************/
void free_temp_sensor_nodes(TempSensorNode **temp_sensors);

#endif