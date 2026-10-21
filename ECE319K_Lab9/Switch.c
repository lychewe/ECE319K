/*
 * Switch.c
 *
 *  Created on: January 12, 2026
 *      Author: Lydia Du
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table
void Switch_Init(void){
    // write this
    IOMUX->SECCFG.PINCM[PA18INDEX] = 0x40081;
    IOMUX->SECCFG.PINCM[PA17INDEX] = 0x40081;
    IOMUX->SECCFG.PINCM[PA16INDEX] = 0x40081;
    IOMUX->SECCFG.PINCM[PB16INDEX] = 0x40081;
 
}
// return current state of switches
uint32_t Switch_In(void){
    // write this
  // return 0; // replace this line
  uint32_t switch1 = ((GPIOA->DIN31_0) & (0x40000))>>18;
  uint32_t switch2 = ((GPIOA->DIN31_0) & 0x20000)>>16;
  uint32_t switch3 = (GPIOA->DIN31_0 & 0x10000)>>14;
  uint32_t switch4 = ((GPIOB->DIN31_0) & 0x10000)>>13;
  uint32_t allswitches = (switch1 | switch2 | switch3 | switch4);
  return allswitches;
}
