/**
 * @file main.c
 * @brief Demo UART echo
 *
 * In this example byte that is received using UART is incremented and sent back
 * to the PC.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 */
#include <msp430.h> 

/**
 * @brief Main function
 *
 * Demo waits until data is received, modifies it and sends back
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;	// Stop watchdog timer

    P4SEL |= BIT4 | BIT5;		// select P4.4 and P4.5 to be used for USCIA1

    // initialize USCIA1
    UCA1CTL1 |= UCSWRST;		// put USCI in reset

    UCA1CTL0 = 0;
    UCA1CTL1 |= UCSSEL__ACLK;	// use ACLK and keep in software reset
    UCA1BRW = 6;						// UCBRx = 6,
    UCA1MCTL |= UCBRS_7;					// UCBRSx = 7 for 4800 bps (ACLK = 32768 Hz)

    UCA1CTL1 &= ~UCSWRST;		// release reset

    while (1)
    {
    	while ((UCA1IFG & UCRXIFG) == 0);		// poll if something is received
    	UCA1TXBUF = UCA1RXBUF + 1;				// send received ASCII code + 1
    }
}
