/**
 * @file    main.c
 * @brief   Demo LED blink
 *
 * In this example two LEDs are toggled periodically:
 * LED1 (P2.4) with ~200 ms period, LED2 (P2.5) with ~400 ms period.
 *
 * @date    2026
 * @author  Filip Radojevic (filip.r@etf.bg.ac.rs)
 *
 * @version [1.2 @ 12/2026] Added second LED with ~400 ms period.
 * @version [1.1 @ 03/2019] Changed delay to 100ms.
 * @version [1.0 @ 03/2017] Initial version
 */

#include <msp430.h> 
#include "stdint.h"

/**
 * @brief Delay count which gives ~100ms delay
 *
 * CPU works at 1.048576 MHz f = 1 048 576
 * t = 1/f; t = 1s -> f = 1 048 576
 * t = 100ms -> f1 = f/10 = 104 857.6  ~ 104 857 round it
 */
#define DELAY_CNT       (104857)

/**
 * @brief Main function
 *
 * Demo blinks LED with ~200ms period
 */

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    P2DIR |= BIT4|BIT5;              // Configure P2.4/P2.5 as out
    uint8_t toggleLed2 = 0;          // Flag for led2

    while (1)
    {
        // Begin super loop
        P2OUT ^= BIT4;             // Toggle P2.4 LED1

        __delay_cycles(DELAY_CNT); // Wait for 100ms

        toggleLed2++;              // 100ms passed

        if(toggleLed2 == 2){       // Did 200ms pass?
            P2OUT ^= BIT5;         // Toggle P2.5 LED2
            toggleLed2 = 0;        // Reset software timer
        }
    }
}
