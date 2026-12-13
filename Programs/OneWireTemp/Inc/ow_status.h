#ifndef ow_status_h
#define ow_status_h
typedef enum OwStatus {
    OW_OK = 0,
    OW_MALLFOC_FAILURE = -1,
    OW_CRC_INVALID = -2,
    OW_INVALID_SEARCH_RESP = -3,
    OW_NO_TEM_SENSORS = -4,
} OwStatus;
#endif