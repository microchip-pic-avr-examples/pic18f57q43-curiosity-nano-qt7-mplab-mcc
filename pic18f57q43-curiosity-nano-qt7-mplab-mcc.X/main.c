 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
? [2025] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/system/system.h"


uint8_t sliderPosition = 0u;

void touch_status_display(void);
/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();
    // If using interrupts in PIC18 High/Low Priority Mode you need to enable the Global High and Low Interrupts 
    // If using interrupts in PIC Mid-Range Compatibility Mode you need to enable the Global Interrupts 
    // Use the following macros to: 

    // Enable the Global Interrupts 
    INTERRUPT_GlobalInterruptEnable(); 

    // Disable the Global Interrupts 
    //INTERRUPT_GlobalInterruptDisable();
    TRISCbits.TRISC4 = 0; 
    LATCbits.LATC4 = 0;


    while(1)
    {
         MTOUCH_Service_Mainloop();
      
         touch_status_display();
    }    
}

void touch_status_display(void)
{
    // Button status
    

    if (MTOUCH_Button_isPressed(0)) 
    {
        IO_RB2_SetLow();   // LED ON
    } else 
    {
        IO_RB2_SetHigh();  // LED OFF
    }
    

    // Slider status
    uint8_t slider_active = MTOUCH_Slider_isPressed(0);
    uint8_t slider_position = MTOUCH_Slider_Position_Get(0);

    // Turn all slider LEDs OFF by default
    IO_RA1_SetHigh();
    IO_RA5_SetHigh();
    IO_RA0_SetHigh();
    IO_RD4_SetHigh();
    IO_RB1_SetHigh();
    IO_RC5_SetHigh();

    if (slider_active) 
    {
        IO_RA1_SetLow(); // 1st LED ON

        if (slider_position > 43) 
        {
            IO_RA5_SetLow(); // 2nd LED ON
        }
        if (slider_position > 85) 
        {
            IO_RA0_SetLow(); // 3rd LED ON
        }
        if (slider_position > 120) 
        {
            IO_RD4_SetLow(); // 4th LED ON
        }
        if (slider_position > 165) 
        {
            IO_RB1_SetLow(); // 5th LED ON
        }
        if (slider_position > 213) 
        {
            IO_RC5_SetLow(); // 6th LED ON
        }
    }
}