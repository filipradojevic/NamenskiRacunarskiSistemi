/**
 * @file main.c
 * @brief Demo Button Toggle
 *
 * In this example one LED is toggled every time one button is pressed.
 *
 * @date   2021
 * @author Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <msp430.h>
#include <stdint.h>

/**
 * @brief Main function
 *
 * Demo toggles one LED every time one button is pressed
 */
int main(void)
{
    // variable for storing previous button state to detect edge
    uint8_t P1IN_old = 0;

    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    P2DIR |= BIT4;              // set P2.4 as out
    P1DIR &= ~BIT4;             // set P1.4 as in
    P1REN |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1OUT |= BIT4;              // This is important because there is no PullUp Resistor on the board

    while (1)
    {
        // check if falling edge is detected
        if (((P1IN_old & BIT4) != 0) && ((P1IN & BIT4) == 0))
        {
            P2OUT ^= BIT4;
        }
        P1IN_old = P1IN;    // backup value for next iteration
    }
}
