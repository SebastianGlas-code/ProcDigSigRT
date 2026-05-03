//#############################################################################
//
// FILE:   PDSTR_TP1_main.c
//
//! \addtogroup driver_example_list
//! <h1>Empty Project Example</h1> 
//!
//! This example is an empty project setup for Driverlib development.
//!
//
//#############################################################################

//
// Included Files
//
#include "board.h"
#include "driverlib.h"
#include "device.h"

//
// Global Variables
//
uint32_t bl_counter = 0;

//
// Main
//
int main(void)
{
    //
    // Initialize device clock, peripheral clocks and interrupts
    //
    Device_init();

    //
    // Board Initialization
    //
    Board_init();

    //
    // Enable PIPE Global Interrupt (for INTs and RTINTs) and INT enable in CPU.
    //
    ENINT;
    Interrupt_enableGlobal();

    uint32_t led_ctr = 0;
    while(1)
    {
        if ( (bl_counter- led_ctr) > 500000)
        {
            GPIO_togglePin(GPIO_LED_GREEN);
            led_ctr = bl_counter;
        }

        const int32_t data = UART_readCharNonBlocking(UART_LINK_BASE);
        if(data != -1 )
            UART_writeChar(UART_LINK_BASE, (uint8_t)data);

        
        DEVICE_DELAY_US(1);
        bl_counter ++;
        
    }
}

//
// End of File
//
