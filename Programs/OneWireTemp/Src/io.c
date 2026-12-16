/**
 ******************************************************************************
 * @file    io.c
 * @author  Georg Schümann, Xuan Hoang Duy Trinh
 * @brief   Konfiguriert und steuert den Anschluss über GPIO.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "io.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>
#define PIN2 1U
#define PIN1 0U

#define TWO_BYTE_OFFSET 16

void set_pin_default() {
   GPIOD->BSRR = 1U << PIN2;
   set_pin1_open_drain();
}

void set_pin1_input() { GPIOD->MODER &= ~(0x03U << (2U * PIN1)); }

void set_pin1_output() {
   GPIOD->MODER &= ~(0x03U << (2U * PIN1));
   GPIOD->MODER |= (0x01U << (2U * PIN1));
}

void set_pin1_low() { GPIOD->BSRR = 1U << (TWO_BYTE_OFFSET + PIN1); }

void set_pin1_high() { GPIOD->BSRR = 1U << PIN1; }

void set_pin1_push_pull() { GPIOD->OTYPER &= ~(1U << PIN1); }

void set_pin1_open_drain() { GPIOD->OTYPER |= (1U << PIN1); }

uint32_t read_pin1() { return (GPIOD->IDR >> PIN1) & 1; }
