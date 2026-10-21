/*
 * LED.c
 *
 *  Created on: Nov 5, 2023
 *      Author: Lydia Du
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table

// initialize your LEDs
void LED_Init(void){
    // write this
    IOMUX->SECCFG.PINCM[PA8INDEX] = 0x81;
    GPIOA->DOE31_0 |= 0x100; //PA8 output
    IOMUX->SECCFG.PINCM[PA27INDEX] = 0x81;
    GPIOA->DOE31_0 |= 0x08000000; //PA27 output
    IOMUX->SECCFG.PINCM[PA26INDEX] = 0x81;
    GPIOA->DOE31_0 |= 0x04000000; // PA26 output

}
// data specifies which LED to turn on
void LED_On(uint32_t data){
    // write this
    // use DOUTSET31_0 register so it does not interfere with other GPIO
    if (data == 4) { //4 js used to identify red led
        GPIOA->DOUTSET31_0 = 0x100;
    }
    if (data == 26) {
        GPIOA->DOUTSET31_0 = 0x04000000;
    }
    if (data == 27) {
        GPIOA->DOUTSET31_0 = 0x08000000;
    }

}

// data specifies which LED to turn off
void LED_Off(uint32_t data){
    // write this
    // use DOUTCLR31_0 register so it does not interfere with other GPIO
    if(data == 4) {
        GPIOA->DOUTCLR31_0 = 0x100;
    }
    if(data == 26) {
        GPIOA->DOUTCLR31_0 = 0x04000000;
    }
    if(data == 27) {
        GPIOA->DOUTCLR31_0 = 0x08000000;
    }
}

// data specifies which LED to toggle
void LED_Toggle(uint32_t data){
    // write this
    // use DOUTTGL31_0 register so it does not interfere with other GPIO
 
}
