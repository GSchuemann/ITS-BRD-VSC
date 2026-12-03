#include "timer.h"
#include <stdint.h>


void delay_ms(uint32_t delay) {
    uint32_t timestamp = getTimeStamp();
    while (getTimeStamp() - timestamp < delay * 1000 * TICKS_PER_US ) {
        //sleeping
    }
}

void delay_us(uint32_t delay) {
    uint32_t timestamp = getTimeStamp();
    while (getTimeStamp() - timestamp < delay  * TICKS_PER_US ) {
        //sleeping
    }
}