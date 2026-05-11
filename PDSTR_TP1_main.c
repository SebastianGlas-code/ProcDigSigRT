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
#include "uart_command.h"
#include <stdio.h>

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

    UART_Command_Init();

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

        UART_Command cmd;
        if (UART_Command_GetCommand(&cmd)) {
            // Process the command
            unsigned int result = UART_Command_Process(&cmd);
            cmd.error = result;
            
            // Send response with complete command: {xxxx,yy,R,dddddddd,eeee}
            char response[50];
            sprintf(response, "{%04X,%02X,%c,%08lX,%04X}\n", 
                    cmd.index, cmd.sub_index, cmd.op_type, cmd.data, result);
            UART_Command_Send(response);
        }
        
        DEVICE_DELAY_US(1);
        bl_counter ++;
    }
}

//
// End of File
//
