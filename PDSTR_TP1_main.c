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
#include "PDSTR_EPWM.h"
#include "PDSTR_ADC.h"
#include "PDSTR_DDS.h"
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
    // Disable sync(Freeze clock to PWM as well)
    //
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    //
    // Board Initialization
    //
    Board_init();


    UART_Command_Init();
    Adc_Start();
    Epwm_Start();
    DDS_Init();

    //
    // Enable sync and clock to PWM
    //
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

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

        UART_Command_Background();

        Adc_ProcessBackground();
        
        DEVICE_DELAY_US(1);
        bl_counter ++;
    }
}

//
// End of File
//
