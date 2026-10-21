// Sound.c
// Runs on MSPM0
// Sound assets in sounds/sounds.h
// your name
// your data 
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "Sound.h"
#include "sounds/sounds.h"
#include "../inc/DAC5.h"
#include "../inc/Timer.h"
#include "ff.h"
#include "diskio.h"

#define BUFSIZE8 512
uint8_t Buf[BUFSIZE8];
uint8_t Buf2[BUFSIZE8];
uint32_t Count8;
uint8_t *front8;      // buffer being output to DAC
uint8_t *back8;       // buffer being loaded from SDC
int flag8;            // 1 means need data into back buffer
uint8_t SoundFlag;    // 0 = playing, 1 = song finished
uint32_t BufCount8;   // current buffer index
uint32_t TotalBufs8;  // total buffers for current song
uint8_t SoundReady=0;

FIL Handle;
FRESULT Fresult;




// setting up systick here
void SysTick_IntArm(uint32_t period, uint32_t priority){
  SysTick->CTRL = 0x00;      // disable SysTick during setup
  SysTick->LOAD = period-1;  // reload value
  SCB->SHP[1] = (SCB->SHP[1]&(~0xC0000000))|(priority<<30); // priority 2
  SysTick->VAL = 0;          // any write to VAL clears COUNT and sets VAL equal to LOAD
  SysTick->CTRL = 0x07;      // enable SysTick with 80 MHz bus clock and interrupts
}

// initialize a 11kHz SysTick, however no sound should be started
// initialize any global variables // what ones do I need here?
// Initialize the 5-bit DAC
uint8_t songnumber, i;
void Sound_Init(void){
    // Reset DAC and VREF - VREF is the refernce voltage to which the DAC will operate
    // RSTCLR
    //   bits 31-24 unlock key 0xB1
    //   bit 1 is Clear reset sticky bit
    //   bit 0 is reset DAC
  VREF->GPRCM.RSTCTL = 0xB1000003;
  DAC0->GPRCM.RSTCTL = 0xB1000003;
    // Enable power DAC and VREF
    // PWREN
    //   bits 31-24 unlock key 0x26
    //   bit 0 is Enable Power
  VREF->GPRCM.PWREN = 0x26000001;
  DAC0->GPRCM.PWREN = 0x26000001;

  VREF->CLKSEL = 0x00000008; // bus clock
  VREF->CLKDIV = 0; // divide by 1
  VREF->CTL0 = 0x0001;
  // bit 8 SHMODE = off
  // bit 7 BUFCONFIG=0 for 2.5 (=1 for 1.4)
  // bit 0 is enable
  VREF->CTL2 = 0;
  // bits 31-16 HCYCLE=0
    // bits 15-0 SHCYCLE=0
  while((VREF->CTL1&0x01)==0){}; // wait for VREF to be ready
  // CTL0
  // bit 16 DFM 0 straight binary
  // bit 8 RES 1 12-bit
  // bit 0 ENABLE 1 for on, 0 for disable
  DAC0->CTL0 = 0x0100; // 12-bit, straight, disable
  // CTL1
  // bit 24 OPS 1 OUT0 is selected
  // bit 9 REFSN 0 VR- is VrefN, 1 for analog ground
  // bit 8 REFSP 1 VR+ is VrefP, 0 for analog supply
  // bit 1 AMPHIZ 0 HiZ when disabled
  // bit 0 AMPEN 1 enabled
  DAC0->CTL1 = (1<<24)|(1<<9)|(1<<8)|1; // 0 to 2.5V
 // DAC0->CTL1 = (1<<24)|(1<<9)|1; // 0 to 3.3V
  DAC0->CTL2 = 0; // no DMA, no FIFO trigger
  // CTL3
  // bits 11-8 STIMCONFIG n=0 for 500 sps
  //     for n = 0 to 5 500*2^n sps (500 to  16k)
  //     n=6 100 ksps
  //     n=7 200 ksps
  //     n=8 500 ksps
  //     n=9 1 Msps
  // bit 0 STIMEN =0 disable sample time generator
  DAC0->CTL3 = 0x0700; // no sample time generator
  DAC0->CTL0 = 0x0101; // 12-bit, straight, enable

  //char *filename;
 // uint32_t filesize;

 int32_t successfulreads;
 f_read(&Handle, front8, BUFSIZE8, &successfulreads); // plays immediately
 f_read(&Handle, back8, BUFSIZE8, &successfulreads);  // ready for first swap
  BufCount8 = 2;  // already consumed 2 buffers
  flag8 = 0;      // main loop doesn't need to refill yet

  
SysTick_IntArm(80000000/11025, 0); // 7273 is the period in busclocks for 11kHz and 0 (highest prority) - we need the audio to be constantly playing
}

// volatile forces read from RAM - more accurate?



void SysTick_Handler(void){ // called at 11 kHz
    //if(SoundFlag||!SoundReady) return;    // song done, do nothing
  if (SoundFlag) { DAC0->DATA0 = 0x800; return; }
    // output current sample, scale 8-bit (0-255) to 12-bit (0-4080) by left shifting 4
    uint32_t data1 = front8[Count8] << 4;
  DAC0->DATA0 = data1; // dac out
    Count8++; // go to the next buffer entry

    if(Count8 == BUFSIZE8) {    // finished this 512-byte buffer
        Count8 = 0;
        uint8_t *pt = front8;
        front8 = back8;         // freshly loaded back becomes new front
        back8 = pt;             // old front becomes new back to fill
        flag8 = 1;              // signal main loop: refill back8
        BufCount8++; // 
    }
}


void StartSong(int song) {
    // disable ISR while setting up shared state
    SysTick->CTRL = 0x05;

     SoundReady=1;

    char *filename;
    uint32_t filesize;
    
    if(song == 1){
        filename = "Timber.bin";
        filesize = 246560; // actual byte size
        TotalBufs8 = filesize/512;
    } else if(song == 2){
        filename = "oneD.bin";
        filesize = 57085;  // actual byte size
        TotalBufs8 = filesize/512;
    } else {
        filename = "Firework.bin";
        filesize = 209042;  // actual byte size
        TotalBufs8 = filesize/512;
    }


    //TotalBufs8 = filesize / BUFSIZE8;

    // close any previously open file, open the new one
    f_close(&Handle);
    f_open(&Handle, filename, FA_READ);

    // reset all state
    front8 = Buf2;
    back8 = Buf;
    Count8 = 0;
    BufCount8 = 0;
    SoundFlag = 0;

    // pre-load both buffers with real audio data BEFORE enabling ISR
    // so there is zero garbage/glitch at the start
    /*uint32_t successfulreads;
    f_read(&Handle, front8, BUFSIZE8, &successfulreads); // plays immediately
    f_read(&Handle, back8, BUFSIZE8, &successfulreads);  // ready for first swap
    BufCount8 = 2;  // already consumed 2 buffers
    flag8 = 0;      // main loop doesn't need to refill yet*/

    // enable ISR last — real audio from sample 0, no garbage
    SysTick->CTRL = 0x07;
}