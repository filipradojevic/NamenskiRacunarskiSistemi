/**
 * @file main.c
 * @brief Demo Button glow
 *
 * In this example one LED is turned on as long as one button is pressed.
 *
 * @date 2021
 * @author Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <msp430.h> 

/**
 * @brief Main function
 *
 * Demo turns on LED as long as one button is pressed
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    P2DIR |= BIT4;              // set P2.4 as out
    P1DIR &= ~BIT4;             // set P1.4 as in
    P1REN |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1OUT |= BIT4;              // This is important because there is no PullUp Resistor on the board
    while (1)
    {
        if ((P1IN & BIT4) != 0)
        {
            // button is not pressed, turn off LED
            P2OUT &= ~BIT4;
        }
        else
        {
            // button is pressed, turn on LED
            P2OUT |= BIT4;
        }
    }
}
