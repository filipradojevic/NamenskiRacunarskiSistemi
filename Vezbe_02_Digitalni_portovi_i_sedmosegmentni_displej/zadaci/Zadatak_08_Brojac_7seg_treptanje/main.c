/**
 * @file main.c
 * @brief Demo Button 7seg Blinking
 *
 * In this example value stored in variable counter is incremented and displayed on a
 * sevenseg display every time when button SW1 is pressed. Button press is detected using interrupt.
 * Active 7seg display blink with period of 1s
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <stdint.h>
#include <msp430.h>
#include "ETF_5529_HAL/hal_7seg.h"

volatile uint8_t counter = 0;

/**
 * @brief Main function
 *
 * Main function only initializes ports and enables global interrupts
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    //Initialize displays and enable display 1
    HAL_7Seg_Init();
    HAL_7SEG_DISPLAY_1_ON;
    HAL_7Seg_WriteDigit(counter);

    //Configure switch SW1 to generate interrupt when it is pressed
    P1DIR &= ~BIT4;             // set P1.4 as in
    P1REN |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1OUT |= BIT4;              // This is important because there is no PullUp Resistor on the board
    P1IES |= BIT4;              // set P1.4 irq as h->l transition
    P1IFG &= ~BIT4;             // clear P1.4 IFG
    P1IE |= BIT4;               // enable P1.4 irq

    __enable_interrupt();

    while(1){
        HAL_7SEG_DISPLAY_1_ON;
        __delay_cycles(104857);
        HAL_7SEG_DISPLAY_1_OFF;
        __delay_cycles(104857);
    }
}

/**
 * @brief PORT2 Interrupt service routine
 *
 * ISR debounces P2.4 and calls WriteLed function when button is pressed.
 */
void __attribute__ ((interrupt(PORT1_VECTOR))) P1ISR (void)
{
    __delay_cycles(1000);

    if ((BIT4 & P1IFG) != 0)                // check if P2.4 flag is set
    {
        if ((BIT4 & P1IN) == 0)             // check if P2.4 is still pressed
        {
            counter +=1;
            counter = counter == 10 ? 0 : counter;
            HAL_7Seg_WriteDigit(counter);

        }
        P1IFG &= ~BIT4;             // clear interrupt flag
    }

    return;
}
