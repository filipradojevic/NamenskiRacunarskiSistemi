/**
 * @file main.c
 * @brief Demo Button 7seg selection
 *
 * In this example value stored in variable counter is incremented and displayed on a
 * selected sevenseg display every time when button SW1 is pressed. Buttons press are detected using interrupt.
 * Active display is change every time when button SW2 is pressed.
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <stdint.h>
#include <msp430.h>
#include "ETF_5529_HAL/hal_7seg.h"

volatile uint8_t counter = 0;

typedef enum{
    DISP1,
    DISP2
}active_display;

active_display activeDisplay;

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
    activeDisplay = DISP1;

    //Configure switch SW1 to generate interrupt when it is pressed
    P1DIR &= ~(BIT4|BIT5);             // set P1.4 and P1.5 as input pins
    P1REN |= (BIT4|BIT5);              // This is important because there is no PullUp Resistor on the board
    P1OUT |= (BIT4|BIT5);              // This is important because there is no PullUp Resistor on the board
    P1IES |= (BIT4|BIT5);              // set P1.4 and P1.5 irq as h->l transition
    P1IFG &= ~(BIT4|BIT5);             // clear P1.4 and P1.5 IFG
    P1IE |= (BIT4|BIT5);               // enable P1.4 and P1.5 irq

    __enable_interrupt();

    while(1){
        switch(activeDisplay){
        case DISP1:
            HAL_7SEG_DISPLAY_1_ON;
            HAL_7SEG_DISPLAY_2_OFF;
            HAL_7Seg_WriteDigit(counter);
            break;
        case DISP2:
            HAL_7SEG_DISPLAY_2_ON;
            HAL_7SEG_DISPLAY_1_OFF;
            HAL_7Seg_WriteDigit(counter);
            break;
        }
    }
}

/**
 * @brief PORT1 Interrupt service routine
 *
 */
void __attribute__ ((interrupt(PORT1_VECTOR))) P1ISR (void)
{
    if ((BIT4 & P1IFG) != 0)                // check if P1.4 flag is set
    {
        __delay_cycles(1000);
        if ((BIT4 & P1IN) == 0)             // check if P1.4 is still pressed
        {
            counter +=1;
            counter = counter == 10 ? 0 : counter;
        }
        P1IFG &= ~BIT4;             // clear interrupt flag
    }
    if ((BIT5 & P1IFG) != 0)                // check if P1.5 flag is set
    {
        __delay_cycles(1000);
        if ((BIT5 & P1IN) == 0)             // check if P1.5 is still pressed
        {
            activeDisplay = (activeDisplay == DISP1) ? DISP2 : DISP1;
        }
        P1IFG &= ~BIT5;             // clear interrupt flag
    }

    return;
}
