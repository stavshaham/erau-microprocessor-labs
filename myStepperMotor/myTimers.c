//*****************************************************************************
//
// timers.c - Timers example.
//
// Copyright (c) 2011-2017 Texas Instruments Incorporated.  All rights reserved.
// Software License Agreement
// 
// Texas Instruments (TI) is supplying this software for use solely and
// exclusively on TI's microcontroller products. The software is owned by
// TI and/or its suppliers, and is protected under applicable copyright
// laws. You may not combine this software with "viral" open-source
// software in order to form a larger program.
// 
// THIS SOFTWARE IS PROVIDED "AS IS" AND WITH ALL FAULTS.
// NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT
// NOT LIMITED TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. TI SHALL NOT, UNDER ANY
// CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL, OR CONSEQUENTIAL
// DAMAGES, FOR ANY REASON WHATSOEVER.
// 
// This is part of revision 2.1.4.178 of the DK-TM4C123G Firmware Package.
//
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_ints.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/debug.h"
#include "driverlib/fpu.h"
#include "driverlib/interrupt.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/rom.h"
#include "grlib/grlib.h"
#include "drivers/cfal96x64x16.h"
#include "driverlib/gpio.h"
#include "driverlib/adc.h"
#include "driverlib/uart.h"
#include "utils/uartstdio.h"
#include "driverlib/pin_map.h"
#include "driverlib/pwm.h"

#define MOTOR_OFF (0x00)
#define STEPS_PER_REV (200)
#define INIT_RPM (60)
#define MIN_RPM (1)
#define MAX_RPM (150)

// ---- State Tracker

// --- GLOBAL VARIABLES
uint32_t pui32ADC0Value[1];
uint32_t spin;
tContext g_sContext;


//Bool for LED flash enable
bool isFlashEnabled = false; 

//bool for splash screen
bool isSplashScreen = false;

// ---- Function Prototypes

// User defined fucntion for processing menu commands STEP #12
void process_menu(int32_t i32char);

// User defined function for printing menu: 
void print_menu(void); 

const uint8_t full_step_array[4] = {0x0C, 0x06, 0x03, 0x09};
const uint8_t wave_step_array[4] = {0x08, 0x04, 0x02, 0x01};
uint8_t mode = 0; // 0 = full step, 1 = wave_step
uint16_t RPM = 1;
uint8_t i = 0;
uint8_t reverse = 0;
char toPrint[100];
char printRPM[100];
uint8_t show = 0;
uint8_t toSpin = 0;
uint8_t current = 0;

//*****************************************************************************
//
//! \addtogroup example_list
//! <h1>Timer (timers)</h1>
//!
//! This example application demonstrates the use of the timers to generate
//! periodic interrupts.  One timer is set up to interrupt once per second and
//! the other to interrupt twice per second; each interrupt handler will toggle
//! its own indicator on the display.
//
//*****************************************************************************

//*****************************************************************************
//
// Flags that contain the current value of the interrupt indicator as displayed
// on the CSTN display.
//
//*****************************************************************************
uint32_t g_ui32Flags;

//*****************************************************************************
//
// Graphics context used to show text on the CSTN display.
//
//*****************************************************************************

//*****************************************************************************
//
// The error routine that is called if the driver library encounters an error.
//
//*****************************************************************************
#ifdef DEBUG
void
__error__(char *pcFilename, uint32_t ui32Line)
{
}
#endif



//*****************************************************************************
//
// The UART interrupt handler.
//
//*****************************************************************************
void
UARTIntHandler(void)
{
    uint32_t ui32Status;

    //
    // Get the interrrupt status.
    //
    ui32Status = UARTIntStatus(UART0_BASE, true);

    //
    // Clear the asserted interrupts.
    //
    UARTIntClear(UART0_BASE, ui32Status);

    //
    // Loop while there are characters in the receive FIFO.
    //
    while(UARTCharsAvail(UART0_BASE))
    {
        int32_t local_char;
        local_char = UARTCharGetNonBlocking(UART0_BASE);

        if(local_char != -1)
        {
            process_menu(local_char);
        }
    }
}

//*****************************************************************************
//
// \ a string to the UART.
//
//*****************************************************************************
void
UARTSend(const uint8_t *pui8Buffer, uint32_t ui32Count)
{
    //
    // Loop while there are more characters to send.
    //
    while(ui32Count--)
    {
        //
        // Write the next character to the UART.
        //
        UARTCharPut(UART0_BASE, *pui8Buffer++);
    }
}

//*****************************************************************************
//
// The interrupt handler for the first timer interrupt.
//
//*****************************************************************************
void
Timer0IntHandler(void)
{
    //
    // Clear the timer interrupt.
    //
    ROM_TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    
    //
    // Trigger the ADC conversion.
    //
    ADCProcessorTrigger(ADC0_BASE, 0);
   
    //
    // Read ADC Value.
    //
    ADCSequenceDataGet(ADC0_BASE, 0, pui32ADC0Value);

    spin = pui32ADC0Value[0];
    if (toSpin == 1) {
      uint8_t mapped = (spin* 200) / 4095;
      if (current < mapped) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, full_step_array[i]);
        current++;
      } else if (current > mapped) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, full_step_array[3 - i]);
        current--;
      }
    }
    else if (show == 1) {
      if (mode == 0 && reverse == 0) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, full_step_array[i]);
      } else if (mode == 1 && reverse == 0) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, wave_step_array[i]);
      } else if (mode == 0 && reverse == 1) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, full_step_array[3 - i]);
      } else if (mode == 1 && reverse == 1) {
        GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, wave_step_array[3 - i]);
      }
    } else {
      GPIOPinWrite(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3, MOTOR_OFF);
    }
    
    i = (i + 1) % 4;
    
}

//*****************************************************************************
//
// The interrupt handler for the second timer interrupt.
//
//*****************************************************************************
/*
void
Timer1IntHandler(void)
{
      // Clear the timer interrupt.
    //
    ROM_TimerIntClear(TIMER1_BASE, TIMER_TIMA_TIMEOUT);
    
    // SHOULD ALWAYS INCREMENT ONLY DISPLAY WHEN DIVIDED BY 10
    SRV++;
    
    if (printSRV) {
          sprintf(showSRV, "%d ", SRV);
          ROM_IntMasterDisable();
          GrStringDraw(&g_sContext, showSRV, -1, 58, 46, 1);
          ROM_IntMasterEnable();
    } 

}
*/


// RPM to Countdown
uint32_t RPMToCountdown() {
  if (RPM == 0) 
    return 0;
  
  return (SysCtlClockGet() / ((STEPS_PER_REV * RPM)/60)) - 1;
}


//*****************************************************************************
//
// This example application demonstrates the use of the timers to generate
// periodic interrupts.
//
//*****************************************************************************
int
main(void)
{
    volatile uint32_t ui32Loop;
    tRectangle sRect;

    //
    // Enable lazy stacking for interrupt handlers.  This allows floating-point
    // instructions to be used within interrupt handlers, but at the expense of
    // extra stack usage.
    //
    FPULazyStackingEnable();

    //
    // Set the clocking to run directly from the crystal.
    //
    ROM_SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_OSC_MAIN |
                       SYSCTL_XTAL_16MHZ);
    
    

    //
    // Initialize the display driver.
    //
    CFAL96x64x16Init();

    //     ------------------- Sad configuration for ADC: -----------------------
    // The ADC0 peripheral must be enabled for use.
    //

    
    
    //
    // Initialize the graphics context and find the middle X coordinate.
    //
    GrContextInit(&g_sContext, &g_sCFAL96x64x16);

    //
    // Fill the top part of the screen with blue to create the banner.
    //
    sRect.i16XMin = 0;
    sRect.i16YMin = 0;
    sRect.i16XMax = GrContextDpyWidthGet(&g_sContext) - 1;
    sRect.i16YMax = 9;
    GrContextForegroundSet(&g_sContext, ClrDarkBlue);
    GrRectFill(&g_sContext, &sRect);

    //
    // Change foreground for white text.
    //
    GrContextForegroundSet(&g_sContext, ClrWhite);

    
    
    //UART
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    
    //check if pheripheral access is enabled 
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA))
    {
    }
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    
    //check if pheripheral access is enabled 
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0))
    {
    }
    //
    // Configure the UART for 115,200, 8-N-1 operation.
    //
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 115200,
                            (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                             UART_CONFIG_PAR_NONE));
    
    //
    // Set GPIO A0 and A1 as UART pins.
    //
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    
    // Enable the UART interrupt.
    //
    ROM_IntEnable(INT_UART0);
    ROM_UARTIntEnable(UART0_BASE, UART_INT_RX | UART_INT_RT);
    
    //led
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOG);
    //check if pheripheral access is enabled 
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOG))
    {
    }
    //Enabling pin 2 (PG2) and setting direction as output
    GPIOPinTypeGPIOOutput(GPIO_PORTG_BASE, GPIO_PIN_2);
    
    // ADC
    // Enable ADC0 for analog inputs Step 7
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

    //check if peripheral access is enabled ADC
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0))
    {
    }

       // Enable Port D
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    // Check if peripheral access is enabled GPIO
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD))
    {
    }
    
    GPIOPinTypeADC(GPIO_PORTD_BASE, GPIO_PIN_7);

    //
    // Enable the first sample sequencer
    //
    ADCSequenceDisable(ADC0_BASE, 0);
    ADCSequenceConfigure(ADC0_BASE, 0, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 0, ADC_CTL_END | ADC_CTL_CH4);
    ADCSequenceEnable(ADC0_BASE, 0); 
    // Enable Port L
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOL);

    // Check if peripheral access is enabled GPIO
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOL))
    {
    }
    
    //Enabling pin 2 (PG2) and setting direction as output
    GPIOPinTypeGPIOOutput(GPIO_PORTL_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);


    
    //
    // Put the application name in the middle of the banner.
    //
    GrContextFontSet(&g_sContext, g_psFontFixed6x8);
    GrStringDrawCentered(&g_sContext, "timers", -1,
                         GrContextDpyWidthGet(&g_sContext) / 2, 4, 0);

    //
    // Initialize timer status display.
    //
    GrContextFontSet(&g_sContext, g_psFontFixed6x8);
    GrStringDraw(&g_sContext, "RPM:", -1, 16, 26, 0);

    //
    // Enable the peripherals used by this example.
    //
    ROM_SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);


    //
    // Enable processor interrupts.
    //
    ROM_IntMasterEnable();

    //
    // Configure the two 32-bit periodic timers.
    //
    ROM_TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    
    ROM_TimerLoadSet(TIMER0_BASE, TIMER_A, ROM_SysCtlClockGet());


    //
    // Setup the interrupts for the timer timeouts.
    //
    ROM_IntEnable(INT_TIMER0A);

    ROM_TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);


    //
    // Enable the timers.
    //
    ROM_TimerEnable(TIMER0_BASE, TIMER_A);


    //
    // Loop forever while the timers run.
    //
    
    print_menu();
    ROM_IntMasterEnable();
    while(1)
    {
      // -----------------------------------------------------------------------------
     
      
      //
      // Display the AIN0 (PE3) digital value on the console.
      //
      // UARTprintf("AIN0 = %4d\r", pui32ADC0Value[0]);
  
      // enabling flash LED
      if(isFlashEnabled)
      {
        // Turn on the LED.
        GPIOPinWrite(GPIO_PORTG_BASE, GPIO_PIN_2, GPIO_PIN_2);

        // Delay for a bit.
        for(ui32Loop = 0; ui32Loop < 200000; ui32Loop++)
        {
        }

        // Turn off the LED.
        GPIOPinWrite(GPIO_PORTG_BASE, GPIO_PIN_2, 0);

        // Delay for a bit.
        for(ui32Loop = 0; ui32Loop < 200000; ui32Loop++)
        {
        }
      }
      
        //enabling splash screen
      if(isSplashScreen)
      {

        // Clears screen
        sRect.i16XMin = 0;
        sRect.i16YMin = 0;
        sRect.i16XMax = 100;
        sRect.i16YMax = 100;
        GrContextForegroundSet(&g_sContext, ClrBlack);
        GrRectFill(&g_sContext, &sRect);
        
        // Splash Screen
        sRect.i16XMin = 0;
        sRect.i16YMin = 0;
        sRect.i16XMax = GrContextDpyWidthGet(&g_sContext) - 1;
        sRect.i16YMax = 9;
        GrContextForegroundSet(&g_sContext, ClrDarkBlue);
        GrRectFill(&g_sContext, &sRect);
        GrContextForegroundSet(&g_sContext, ClrWhite);
        GrContextFontSet(&g_sContext, g_psFontFixed6x8);
        GrStringDrawCentered(&g_sContext, "Nathan Stav", -1,
                             GrContextDpyWidthGet(&g_sContext) / 2, 4, 0);
       
        SysCtlDelay(5000000);
        
        // Clears screen
        sRect.i16XMin = 0;
        sRect.i16YMin = 0;
        sRect.i16XMax = 100;
        sRect.i16YMax = 100; 
        GrContextForegroundSet(&g_sContext, ClrBlack);
        GrRectFill(&g_sContext, &sRect);
        
        
        // For Timer
         sRect.i16XMin = 0;
         sRect.i16YMin = 0;
         sRect.i16XMax = GrContextDpyWidthGet(&g_sContext) - 1;
         sRect.i16YMax = 9;
         GrContextForegroundSet(&g_sContext, ClrDarkBlue);
         GrRectFill(&g_sContext, &sRect);

         //
         // Change foreground for white text.
         //
         GrContextForegroundSet(&g_sContext, ClrWhite);

         //
         // Put the application name in the middle of the banner.
         //
         GrContextFontSet(&g_sContext, g_psFontFixed6x8);
         GrStringDrawCentered(&g_sContext, "timers", -1,
                               GrContextDpyWidthGet(&g_sContext) / 2, 4, 0);

         //
         // Initialize timer status display.
         //
         GrContextFontSet(&g_sContext, g_psFontFixed6x8);
         GrStringDraw(&g_sContext, "RPM:", -1, 16, 26, 0);
        
        
        isSplashScreen = !isSplashScreen;

      }

    }
}


void process_menu(int32_t i32char)
{
    tRectangle sRect;
    switch(i32char)
    {
      case 'm': //print menu 
              print_menu(); 
              break; 
      case 'd': //toggle flashing lED
              isFlashEnabled = !isFlashEnabled; 
              break; 
      case 'c': //clear display
              UARTSend("\f", 1);
              break; 
      case 'p':
            isSplashScreen = !isSplashScreen;
            break;
      case '+':
        if (RPM < 150)
          RPM++;
        
        sprintf(toPrint, "RPM: %d\r\n", RPM);
        sprintf(printRPM, "%d           ", RPM);
        
        ROM_IntMasterDisable();
        GrStringDraw(&g_sContext, printRPM, -1, 50, 26, 1);
        ROM_IntMasterEnable();
        
        UARTSend(toPrint, 10);
        ROM_TimerLoadSet(TIMER0_BASE, TIMER_A, RPMToCountdown());
          break;
      case '-':
        if (RPM > 1)
          RPM--;
        
        sprintf(toPrint, "RPM: %d\r\n", RPM);
        sprintf(printRPM, "%d               ", RPM);
        
        ROM_IntMasterDisable();
        GrStringDraw(&g_sContext, printRPM, -1, 50, 26, 1);
        ROM_IntMasterEnable();
           
        UARTSend(toPrint, 10);
        ROM_TimerLoadSet(TIMER0_BASE, TIMER_A, RPMToCountdown());
        break;
      case 'r':
        mode = (mode + 1) % 2;
        break;
      case 'e':
        reverse = (reverse + 1) % 2;
        break;
      case 't':
        show = (show + 1) % 2;
        break;
      case 's':
        toSpin = (toSpin + 1) % 2;
        break;
      default:
        break;
    }

}

// function to print menu step #14
void print_menu(void)
{
  UARTSend("\r\nMenu: \r\n", 10); 
  UARTSend("m: Print the menu\r\nq: Quit the Program\r\nd: Toggle flashing LED\r\nf: Toggle flood character enable\r\n", 99);
  UARTSend("p: Toggle splash screen\r\n", 26); 
  UARTSend("c: Clear terminal display\r\n", 28);
  UARTSend("+: Increase RPM\r\n", 17); 
  UARTSend("-: Decrease RPM\r\n", 17); 
  UARTSend("r: Change RPM Mode\r\n", 20);
  UARTSend("e: Toggle Reverse Mode\r\n", 24);
  UARTSend("t: Toggle Motor\r\n", 17);
  UARTSend("s: Toggle Spin\r\n", 16);
}

