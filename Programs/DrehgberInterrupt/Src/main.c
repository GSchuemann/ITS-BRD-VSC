/**
 ******************************************************************************
 * @file    main.c
 * @author  Xuan Hoang Duy Trinh, Georg Schümann
 * @brief   Programm was den angeschlossenen Drehgeber ausliest und Winkel sowie
 Geschwindigkeit anzeigt. Dafür läuft eine Superloop, die am Anfange Knöpfe und
 Zeit liest und danach in einen State reingeht.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "main.h"
#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include "display.h"
#include "init.h"
#include "io.h"
#include "phases.h"
#include "stm32f4xx_hal.h"
#include "timer.h"
#include "timing.h"
#include <stdint.h>
#include <stdio.h>
#define OFF_OFFSET 16

void EXTI0_IRQHandler(void)
{
       if (EXTI->PR & (1U << 0))
    {
        EXTI->PR = (1U << 0); // clear pending flag
           printf("Interrupt triggered!\r\n");

    }
   
}

int main(void) {
   initITSboard(); // Initialisierung des ITS Boards

   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false);               // Initialisierung des LCD Boards mit Touch
   initTimer();
   init_display();
   uint32_t buttons;
   enum NextPhase current_phase = INIT;

// Enable GPIOF and SYSCFG clocks
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOFEN;
RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
(void)RCC->APB2ENR; // allow clock-enable write to take effect


// Route EXTI0 to Port F (EXTICR[0], bits 3:0; Port F = 0x5)
SYSCFG->EXTICR[0] =
    (SYSCFG->EXTICR[0] & ~(0xFU << 0)) | (0x5U << 0);

// Configure falling-edge interrupt
EXTI->IMR  &= ~(1U << 0);  // mask while configuring
EXTI->RTSR &= ~(1U << 0);
EXTI->FTSR |=  (1U << 0);
EXTI->PR = (1U << 0);      // clear any pending flag (write 1 to clear)

// Enable EXTI0 in NVIC, then unmask EXTI line
NVIC_SetPriority(EXTI0_IRQn, 2);
NVIC_EnableIRQ(EXTI0_IRQn);
EXTI->IMR |= (1U << 0);

    // EXTI3 entmaskieren
    EXTI->IMR |= (1U << 2); 
   while (1) {
      buttons = read_buttons();
      update_time();
      current_phase = phase_ops[current_phase](buttons);

   }
}