/**
 * @file main.c
 * @brief Demo UART Terminal C
 *
 * In this example ASCII code of 0-9 digit that is received using UART is saved
 * and displayed on 7-segment LED display. When one button is pressed, that
 * ASCII code is sent back to PC.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 */
#include <msp430.h>
#include <stdint.h>
#include "ETF_5529_HAL/hal_7seg.h"

/** macro to convert ASCII code to digit */
#define ASCII2DIGIT(x)		(x - '0')
/** macro to convert digit to ASCII code */
#define DIGIT2ASCII(x)		(x + '0')

/** variable where received character is placed */
volatile uint8_t data = 0;

/**
 * @brief Main function
 *
 * Demo initializes button and UART RX interrupt
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;	// Stop watchdog timer

    // configure 7seg
    HAL_7Seg_Init();
    HAL_7SEG_DISPLAY_1_ON;
    HAL_7SEG_DISPLAY_2_OFF;

    // configure S1 to generate interrupt
    P1DIR &= ~(BIT4);             // set P1.4 and P1.5 as input pins
    P1REN |= (BIT4);              // This is important because there is no PullUp Resistor on the board
    P1OUT |= (BIT4);              // This is important because there is no PullUp Resistor on the board
    P1IES |= (BIT4);              // set P1.4 and P1.5 irq as h->l transition
    P1IFG &= ~(BIT4);             // clear P1.4 and P1.5 IFG
    P1IE |= (BIT4);               // enable P1.4 and P1.5 irq

    // configure UART
    P4SEL |= BIT4 | BIT5;		// configure P4.4 and P4.5 for uart

    UCA1CTL1 |= UCSWRST;		// enter sw reset

    UCA1CTL0 = 0;
    UCA1CTL1 |= UCSSEL__ACLK ;
    UCA1BRW = 3;
    UCA1MCTL = UCBRS_3;			// configure 9600 bps

    UCA1CTL1 &= ~UCSWRST;		// leave sw reset

    UCA1IE |= UCRXIE;			// enable RX interrupt

    //initialize data
    data = '0';
    HAL_7Seg_WriteDigit(ASCII2DIGIT(data));

    __enable_interrupt();		// GIE

    while (1);
}

/**
 * @brief PORT1 ISR
 *
 * On button press send data using UART
 */
void __attribute__ ((interrupt(PORT1_VECTOR))) P2ISR (void)
{
	__delay_cycles(1000);		// debounce time

	if ((P1IFG & BIT4) != 0) {	// check if flag is set
		if ((P1IN & BIT4) == 0)	{ 	// check if still pressed
			UCA1TXBUF = DIGIT2ASCII(data);	// send data
		}
		P1IFG &= ~BIT4;			// clear ifg
	}
}

/**
 * @brief USCIA1 ISR
 *
 * When data is received using UART, save it and display on 7seg display
 */
void __attribute__ ((interrupt(USCI_A1_VECTOR))) UARTISR (void)
{
	switch (UCA1IV)
	{
	case 2:					// RXIFG
		data = ASCII2DIGIT(UCA1RXBUF);	// save data
		HAL_7Seg_WriteDigit(data);
		break;
	default:
		break;
	}
}
