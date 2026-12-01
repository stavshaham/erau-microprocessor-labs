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
// Global Variables
//
//*****************************************************************************
int servoUp = 300;
int servoForward = 300;
int servoLeft = 300;
int servoOpen = 300;

//*****************************************************************************
//
// Function Prototypes
//
//*****************************************************************************
void process_menu(int32_t i32char);
void print_menu(void); 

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
        local_char = UARTCharGet(UART0_BASE);

        if(local_char != -1)
        {
            process_menu(local_char);
        }
    }
}

//*****************************************************************************
//
// Send a string to the UART.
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
// This example application demonstrates the use of the timers to generate
// periodic interrupts.
//
//*****************************************************************************
int
main(void)
{
    tRectangle sRect;
    tContext sContext;

    //
    // Enable lazy stacking for interrupt handlers.  This allows floating-point
    // instructions to be used within interrupt handlers, but at the expense of
    // extra stack usage.
    //
    FPULazyStackingEnable();

    //
    // Set the clocking to run directly from the crystal.
    //
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_OSC_MAIN |
                       SYSCTL_XTAL_16MHZ);

    //
    // Initialize the display driver.
    //
    CFAL96x64x16Init();

    //
    // Initialize the graphics context and find the middle X coordinate.
    //
    GrContextInit(&sContext, &g_sCFAL96x64x16);


    
   SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    //Wait GPIOA
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));
    // Configure GPIO A0 and A1 as UART pins.
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_1 | GPIO_PIN_0);
    //Enable UART0 Peripherals
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    //Wait UART0
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0));
    // Configure the UART for 115,200, 8-N-1 operation.
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 115200,(UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE));
    IntEnable(INT_UART0);
    UARTIntEnable(UART0_BASE, UART_INT_RX | UART_INT_RT);
    
    
    
        //
    // Fill the top part of the screen with blue to create the banner.
    //
    sRect.i16XMin = 0;
    sRect.i16YMin = 0;
    sRect.i16XMax = GrContextDpyWidthGet(&sContext) - 1;
    sRect.i16YMax = 9;
    GrContextForegroundSet(&sContext, ClrDarkBlue);
    GrRectFill(&sContext, &sRect);

    //
    // Change foreground for white text.
    //
    GrContextForegroundSet(&sContext, ClrWhite);

    //
    // Put the application name in the middle of the banner.
    //
    GrContextFontSet(&sContext, g_psFontFixed6x8);
    GrStringDrawCentered(&sContext, "Robotic Arm", -1,
                         GrContextDpyWidthGet(&sContext) / 2, 4, 0);

    //
    // Initialize the display and write some instructions.
    //
    GrStringDrawCentered(&sContext, "Connect a", -1,
                         GrContextDpyWidthGet(&sContext) / 2, 20, false);
    GrStringDrawCentered(&sContext, "terminal", -1,
                         GrContextDpyWidthGet(&sContext) / 2, 30, false);
    GrStringDrawCentered(&sContext, "to UART0.", -1,
                         GrContextDpyWidthGet(&sContext) / 2, 40, false);
    GrStringDrawCentered(&sContext, "115000,N,8,1", -1,
                         GrContextDpyWidthGet(&sContext) / 2, 50, false);
      
    
    //
    // Enable the PWM0 peripheral
    //
    SysCtlPeripheralEnable(SYSCTL_PERIPH_PWM0);
    
    //
    // Wait for the PWM0 module to be ready.
    //
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_PWM0))
    {
    }
    
    SysCtlPWMClockSet(SYSCTL_PWMDIV_64);
    
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOM);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOM))
    {
    }
    
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOG);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOG))
    { 
    }
    
    GPIOPinTypePWM(GPIO_PORTG_BASE, GPIO_PIN_6 | GPIO_PIN_7);
    GPIOPinTypePWM(GPIO_PORTM_BASE, GPIO_PIN_6 | GPIO_PIN_7);
    
    GPIOPinConfigure(GPIO_PM6_M0PWM4);
    GPIOPinConfigure(GPIO_PM7_M0PWM5);
    GPIOPinConfigure(GPIO_PG6_M0PWM6);
    GPIOPinConfigure(GPIO_PG7_M0PWM7);
    //
    // Configure the PWM generator for count down mode with immediate updates
    // to the parameters.
    //
    PWMGenConfigure(PWM0_BASE, PWM_GEN_2, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);
    PWMGenConfigure(PWM0_BASE, PWM_GEN_3, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);
    
    //
    // Set the period. For a 50 KHz frequency, the period = 1/50,000, or 20
    // microseconds. 5000 clock ticks at 250kHz = 20ms / 50Hz
    //
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_2, 5000);
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_3, 5000);
    
    //
    // Set the starting position
    //
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_4, servoUp);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_5, servoForward);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_6, servoLeft);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_7, servoOpen);
    
    //
    // Start the timers in generator 2, 3.
    //
    PWMGenEnable(PWM0_BASE, PWM_GEN_2);
    PWMGenEnable(PWM0_BASE, PWM_GEN_3);
    
    // Enable the outputs.
    //
    PWMOutputState(PWM0_BASE, PWM_OUT_4_BIT, true);
    PWMOutputState(PWM0_BASE, PWM_OUT_5_BIT, true);
    PWMOutputState(PWM0_BASE, PWM_OUT_6_BIT, true);
    PWMOutputState(PWM0_BASE, PWM_OUT_7_BIT, true);

    //
    // Enable processor interrupts.
    //
    IntMasterEnable();

    //
    // Loop forever while the timers run.
    //
    
    print_menu();
    while(1)
    {
    }
}

void print_menu() {
  UARTSend("M - Print Menu \r\n", 17);
  UARTSend("W - Forward \r\n", 14);
  UARTSend("S - Backwards \r\n", 16);
  UARTSend("A - Left \r\n", 11);
  UARTSend("D - Right \r\n", 12);
  UARTSend("U - UP \r\n", 9);
  UARTSend("G - Down \r\n", 11);
  UARTSend("O - Open Claw \r\n", 16);
  UARTSend("C - Close Claw \r\n", 17);
  UARTSend("L - Clear Menu \r\n", 17);
}

void process_menu(int32_t i32char)
{
    tRectangle sRect;
    switch(i32char)
    {
      case 'm': //print menu 
        print_menu(); 
        break; 
      case 'l':
        UARTSend("\f", 1);
        break;
      case 'w':
        if (servoForward <= 440) {
          servoForward += 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_4, servoForward);
        }
        break;
      case 's':
         if (servoForward > 260) {
          servoForward -= 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_4, servoForward);
        }
        break;
      case 'a':
        if (servoLeft <= 485) {
          servoLeft += 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_7, servoLeft);
        }
        break;
      case 'd':
        if (servoLeft > 260) {
          servoLeft -= 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_7, servoLeft);
        }
        break;
      case 'o':
        //TODO: OPEN
        if (servoOpen <= 440) {
          servoOpen += 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_6, servoOpen);
        }
        break;
      case 'c':
        //TODO: CLOSE
        if (servoOpen > 280) {
          servoOpen -= 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_6, servoOpen);
        }
        break;
      case 'u':
        if (servoUp > 280) {
          servoUp -= 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_5, servoUp);
        }
        break;
      case 'g':
        if (servoUp <= 460) {
          servoUp += 5;
          PWMPulseWidthSet(PWM0_BASE, PWM_OUT_5, servoUp);
        }
        break;
    }

}