/**
 * @file main.c
 * @brief 7Seg mux
 *
 * In this example value stored in variable counter is incremented and displayed on a
 * multiplexed sevenseg display every time when button SW1 is pressed. Buttons press are detected using interrupt.
 * 
 *
 * @date    2021
 * @author  Haris Turkmanovic (haris@etf.rs)
 *
 */
#include <stdint.h>
#include <msp430.h>
#include "ETF_5529_HAL/hal_7seg.h"

volatile uint16_t counter = 0;
uint8_t     lowDigit;
uint8_t     highDigit;


uint8_t getLowDigit(uint16_t number){
    if(number > 99) return 0x0a;
    return (number - 10*(number/10));
}
uint8_t getHighDigit(uint16_t number){
    if(number > 99) return 0x0a;
    return (number/10);
}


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
    P1DIR &= ~(BIT4);             // set P1.4 and P1.5 as input pins
    P1REN |= (BIT4);              // This is important because there is no PullUp Resistor on the board
    P1OUT |= (BIT4);              // This is important because there is no PullUp Resistor on the board
    P1IES |= (BIT4);              // set P1.4 and P1.5 irq as h->l transition
    P1IFG &= ~(BIT4);             // clear P1.4 and P1.5 IFG
    P1IE |= (BIT4);               // enable P1.4 and P1.5 irq

    __enable_interrupt();

    while(1){
        lowDigit    = getLowDigit(counter);
        highDigit   = getHighDigit(counter);
        switch(activeDisplay){
        case DISP1:
            HAL_7SEG_DISPLAY_1_ON;
            HAL_7SEG_DISPLAY_2_OFF;
            HAL_7Seg_WriteDigit(highDigit);
            activeDisplay = DISP2;
            break;
        case DISP2:
            HAL_7SEG_DISPLAY_2_ON;
            HAL_7SEG_DISPLAY_1_OFF;
            HAL_7Seg_WriteDigit(lowDigit);
            activeDisplay = DISP1;
            break;
        }

        __delay_cycles(1000); // short delay for multiplexing displays
    }
}

/**
 * @brief PORT1 Interrupt service routine
 *
 */
void __attribute__ ((interrupt(PORT1_VECTOR))) P1ISR (void)
{
    __delay_cycles(5000);

    if ((BIT4 & P1IFG) != 0)                // check if P1.4 flag is set
    {
        if ((BIT4 & P1IN) == 0)             // check if P1.4 is still pressed
        {
            counter +=1;
            counter = (counter == 31) ? 0 : counter;
        }
        P1IFG &= ~BIT4;             // clear interrupt flag
    }

    return;
}
