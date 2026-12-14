/**
 * @file    main.c
 * @brief   Demo LED blink
 *
 * In this example one LED is toggled periodically with 200ms period.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 *
 * @version [1.1 @ 03/2019] Changed delay to 100ms.
 * @version [1.0 @ 03/2017] Initial version
 */
#include <msp430.h> 

/**
 * @brief Delay count which gives ~100ms delay
 *
 * CPU works at 1.048576 MHz f = 1 048 576
 * t = 1/f; t = 1s -> f = 1 048 576
 * t = 100ms -> f1 = f/10 = 1 048 57.6  ~ 104 857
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

    P2DIR |= BIT5;              // Configure P2.4 as out

    while (1)
    {
        // wait and toggle
        P2OUT ^= BIT5;             // Toggle P4.3
        __delay_cycles(DELAY_CNT); // Wait for 100ms
    }
}
