/**
 * @file    main.c
 * @brief   Demo Button Toggle ISR
 *
 * In this example one LED is toggled every time one button is pressed.
 * Button press is detected using interrupt.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <msp430.h> 

/**
 * @brief Main function
 *
 * Main function only initializes ports and enables global interrupts
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    P2DIR |= BIT4 | BIT5;       // set P2.4/P2.5 as out
    P2OUT &= ~(BIT4 | BIT5);    // Leds off

    P1DIR &= ~BIT4;             // set P1.4 as in
    P1REN |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1OUT |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1IES |= BIT4;              // set P1.4 irq as h->l transition
    P1IFG &= ~BIT4;             // clear P1.4 IFG
    P1IE |= BIT4;               // enable P1.4 irq

    P1DIR &= ~BIT5;             // set P1.4 as in
    P1REN |= BIT5;              // This is important because there is no PullUp Resistor on the board
    P1OUT |= BIT5;              // This is important because there is no PullUp Resistor on the board
    P1IES |= BIT5;              // set P1.4 irq as h->l transition
    P1IFG &= ~BIT5;             // clear P1.4 IFG
    P1IE |= BIT5;               // enable P1.4 irq

    __enable_interrupt();       // global mask interrupt - enable all interupts

    while(1);
}

/**
 * @brief PORT2 Interrupt service routine
 *
 * ISR debounces P1.4 and toggles LED if falling edge is detected
 */
void __attribute__ ((interrupt(PORT1_VECTOR))) P1ISR (void)
{
    if ((P1IFG & BIT4) != 0)        // check if P1.4 flag is set
    {
        __delay_cycles(1000);       // Debounce
        if ((P1IN & BIT4) == 0)     // check if P1.4 is still pressed
        {
            P2OUT ^= BIT4;          // toggle P1.4
        }
        P1IFG &= ~BIT4;             // clear P1.4 flag
    }

    if ((P1IFG & BIT5) != 0)        // check if P1.5 flag is set
    {
        __delay_cycles(1000);       // Debounce
        if ((P1IN & BIT5) == 0)     // check if P1.5 is still pressed
        {
            P2OUT ^= BIT5;          // toggle P1.5
        }
        P1IFG &= ~BIT5;             // clear P1.5 flag
    }

    return;
}
