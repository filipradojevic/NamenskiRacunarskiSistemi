/**
 * @file main.c
 * @brief Demo UART echo
 *
 * In this example 4 bytes that are received using UART are sent back in
 * reverse order to the PC.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 */
#include <msp430.h> 
#include <stdint.h>

/** buffer where received data is placed */
volatile uint8_t data_buffer[4] = {0};
/** counter used during receive and transmit */
volatile int8_t data_cnt = 0;
/**
 * flag used to signal that receive phase is done and transmit phase can begin
 */
volatile uint8_t receive_done = 0;

/**
 * @brief Main function
 *
 * Demo implements packet receive and transmit transfer
 */
int main(void) {
    WDTCTL = WDTPW | WDTHOLD;	// Stop watchdog timer

    // Initialize UART
    P4SEL |= BIT4 | BIT5;		// enable P3.4 and P3.5 for UART

    UCA1CTL1 |= UCSWRST;		// set software reset

    UCA1CTL1 |= UCSSEL__SMCLK ;	// use SMCLK
    UCA1BRW = 27;				// BR = 27
    UCA1MCTL = UCBRS_2;			// BRS = 2 for 38400 bps

    UCA1CTL1 &= ~UCSWRST;		// release software reset

    UCA1IFG = 0;				// clear IFG
    UCA1IE = UCRXIE;	// enable rx and tx interrupts

    __enable_interrupt();		// GIE

    while(1)
    {
    	if (receive_done == 1) {				// if we are finished receiving
    	    UCA1IE &= ~UCRXIE;                   // disable RX interrupt to prevent new data to
    	                                        // be written in data_buffer
    	    //start sending 4 bytes in reverse order
    	    while(data_cnt > 0){
    	        data_cnt--;
                UCA1TXBUF = data_buffer[data_cnt];	// send one byte of data
                while((UCA1IFG & UCTXIFG) == 0);    // wait until byte is sent
                if(data_cnt == 0){
                    receive_done = 0;                   // clear flag so we don't enter until 4 bytes are received again
                    UCA1IE |= UCRXIE;                   // enable RX interrupt
                    break;
                }
    	    }
    	}
    }
}

/**
 * @brief USCIA1 ISR
 *
 * Implement packet transfers
 */
void __attribute__ ((interrupt(USCI_A1_VECTOR))) UARTISR (void)
{
	switch (UCA1IV)
	{
	case 0:
		break;
	case 2:			// RXIFG
		data_buffer[data_cnt] = UCA1RXBUF;			// save received byte to buffer
		if (data_cnt == 3) {						// if we have received 4 bytes, set receive_done flag
			receive_done = 1;
		}
		data_cnt++;
		break;
	case 4:
	    //never go here
		break;
	}
}
