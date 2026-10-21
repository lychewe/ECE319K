/* ECE319K_Lab5main.c
 * Digital Piano using a Digital to Analog Converter
 * January 12, 2026
 * 5-bit binary-weighted DAC connected to PB4-PB0
 * 4-bit keyboard connected to PB19-PB16
*/

#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "../inc/Clock.h"
#include "../inc/UART.h"
#include "../inc/Timer.h"
#include "../inc/Dump.h"  // student's Lab 3
#include "../inc/DAC5.h"  // student's Lab 5
#include "../inc/Key.h"   // student's Lab 5
#include <stdio.h>
#include <string.h>
// put your EID in the next line
const char EID1[] = "ld28737"; // replace abc123 with your EID

// prototypes to your low-level Lab 5 code
void Sound_Init(uint32_t period, uint32_t priority);
void Sound_Start(uint32_t period);
void Sound_Stop(void);
const uint32_t SinWave[32] = {16, 19, 22, 24, 27, 28, 30, 31, 31, 31, 30, 28, 27, 24, 22, 19, 16, 13, 10, 8, 5, 4, 2, 1, 1, 1, 2, 4, 5, 8, 10, 13}; 

// use main1 to determine Lab5 assignment
void Lab5Grader(int mode);
void Grader_Init(void);
int main1(void){ // main1
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Lab5Grader(0); // print assignment, no grading
  while(1){
  }
}
const uint32_t Inputs[12]={0, 1, 7, 8, 15, 16, 17, 23, 24, 25, 30, 31};
uint32_t Testdata;

// use main2a to perform static testing of DAC, if you have a voltmeter
int main2a(void){ // main2a
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init();   // execute this line before your code
  DAC5_Init();     // your Lab 5 initialization
  if((GPIOB->DOE31_0 & 0x20)==0){
    UART_OutString("access to GPIOB->DOE31_0 should be friendly.\n\r");
  }
  Debug_Init();    // Lab 3 debugging
  while(1){
    for(uint32_t i=0; i<12; i++){ //0-11
      Testdata = Inputs[i];
      DAC5_Out(Testdata);
      // put a breakpoint on the next line and use meter to measure DACout
      // place data in Table 5.3
      Debug_Dump(Testdata);
    }
    if((GPIOB->DOUT31_0&0x20) == 0){
      UART_OutString("DOUT not friendly\n\r");
    }
  }
}
// use main2b to perform static testing of DAC, if you do not have a voltmeter
// attach PB20 (scope uses PB20 as ADC input) to your DACout
// TExaSdisplay scope uses TimerG7, ADC0
// To use the scope, there can be no breakpoints in your code
int main2b(void){ // main2b
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init();   // execute this line before your code
  Lab5Grader(2);   // Scope
  DAC5_Init();     // your Lab 5 initialization
  if((GPIOB->DOE31_0 & 0x20)==0){
    while(1){}; // access to GPIOB->DOE31_0 should be friendly
  }
  Debug_Init();    // Lab 3 debugging
  while(1){
    for(uint32_t i=0; i<12; i++){ //0-11
      Testdata = Inputs[i];
      DAC5_Out(Testdata);
      Debug_Dump(Testdata);
        // use TExaSdisplay scope to measure DACout
        // place data in Table 5.3
        // touch and release S2 to continue
      while(LaunchPad_InS2()==0){}; // wait for S2 to be touched
      while(LaunchPad_InS2()!=0){}; // wait for S2 to be released
      if((GPIOB->DOUT31_0&0x20) == 0){
         while(1){}; // DOUT not friendly
      }
    }
  }
}
// use main3 to perform dynamic testing of DAC,
// In lab, attach your DACout to the real scope
// If you do not have a scope attach PB20 (scope uses PB20 as ADC input) to your DACout
// TExaSdisplay scope uses TimerG7, ADC0
// To perform dynamic testing, there can be no breakpoints in your code
// DACout will be a monotonic ramp with period 32ms,
int main3(void){ // main3
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init();   // execute this line before your code
  Lab5Grader(2);   // Scope
  DAC5_Init();     // your Lab 5 initialization
  Debug_Init();    // Lab 3 debugging
  while(1){
    for(uint32_t i=0; i<32; i++){ //0-31
      DAC5_Out(i);
      Debug_Dump(i);
        // scope to observe waveform
        // place data in Table 5.3
      Clock_Delay1ms(1);
    }
  }
}

// use main4 to debug the four input switches
int main4(void){ // main4
  uint32_t last=0,now;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Key_Init(); // your Lab 5 initialization
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 5, Spring 2026, Step 4. Debug switches\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  while(1){
    now = Key_In(); // Your Lab5 input
    if(now != last){ // change
      UART_OutString("Switch= 0x"); UART_OutUHex(now); UART_OutString("\n\r");
      Debug_Dump(now);
    }
    last = now;
    Clock_Delay(800000); // 10ms, to debounce switch
  }
}

// use main5 to debug your system
// In lab, attach your DACout to the real scope
// If you do not have a scope attach PB20 (scope uses PB20 as ADC input) to your DACout
// TExaSdisplay scope uses TimerG7, ADC0
// To perform dynamic testing, there can be no breakpoints in your code
// DACout will be a sine wave with period/frequency depending on which key is pressed

#define D4 8512 //293.7 Hz... 80mil / (32*frequency)
#define Fsharp4 6757 //370 Hz
#define A4 5682 //440 Hz
#define B4 5062 //493.9 Hz

int main5(void){// main5
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Lab5Grader(2);   // 1=logic analyzer, 2=Scope, 3=grade
  DAC5_Init();     // DAC initialization
  Sound_Init(1,0); // SysTick initialization, initially off, priority 0
  Key_Init();      // Keyboard initialization
  Sound_Start(9956); // start one continuous wave
  uint32_t lastkeyinput = 0;
  while(1){
    uint32_t keyinput = Key_In();
    if(keyinput != lastkeyinput) {
      if(keyinput == 0) {
        Sound_Stop();
      }
      else if((keyinput & 0x01) != 0) {
        Sound_Start(D4);
        Debug_Dump(D4);
      }
      else if((keyinput & 0x02) != 0) {
        Sound_Start(Fsharp4);
        Debug_Dump(Fsharp4);
      }
      else if((keyinput & 0x04) != 0) {
        Sound_Start(A4);
        Debug_Dump(A4);
      }
      else if((keyinput & 0x08) != 0) {
        Sound_Start(B4);
        Debug_Dump(B4);
      }
    }
    lastkeyinput = keyinput;
  }
}
uint32_t last,key; //key, last default initialized to 0
// use main6 to debug/grade your final system
// In lab, attach your DACout to the real scope
// If you do not have a scope attach PB20 (scope uses PB20 as ADC input) to your DACout
// TExaSdisplay scope uses TimerG7, ADC0
// To perform dynamic testing, there can be no breakpoints in your code
// DACout will be a sine wave with period/frequency depending on which key is pressed
int main(void){// main6
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init();   // execute this line before your code
  Lab5Grader(3);   // 1=logic analyzer, 2=Scope, 3=grade
  DAC5_Init();     // DAC initialization
  Sound_Init(1,0); // SysTick initialization, initially off, priority 0
  Key_Init();      // Keyboard initialization
  Debug_Init();    // Lab 3 debugging
  while(1){
// if key goes from not pressed to pressed
//   -call Sound_Start with the appropriate period
//   -call Debug_Dump with period
// if key goes from pressed to not pressed
//   -call Sound_Stop
// I.e., if key has not changed DO NOT CALL start or stop
    key = Key_In(); //initialized above desc for main6 lol
    if(key != last) { //last is global var, default intialized to 0
      if(key == 0) {
        Sound_Stop();
      }
      else if((key & 0x01) != 0) {  //lowest note, pb16
        Sound_Start(D4);
        Debug_Dump(D4);
      }
      else if((key & 0x02) != 0) {
        Sound_Start(Fsharp4);
        Debug_Dump(Fsharp4);
      }
      else if((key & 0x04) != 0) {
        Sound_Start(A4);
        Debug_Dump(A4);
      }
      else if((key & 0x08) != 0) {
        Sound_Start(B4);
        Debug_Dump(B4);
      }
      last = key;
    }
    Clock_Delay(800000); // 10ms, to debounce switch
  }
}
// To grade you must connect PB20 to your DACout
// Run main5 with Lab5Grader(3);   // Grader
// Observe Terminal window

// ARM SysTick period interrupts
// Input: interrupts every 12.5ns*period
//        priority is 0 (highest) to 3 (lowest)
void Sound_Init(uint32_t period, uint32_t priority){
  // write this
  DAC5_Init(); 
  SysTick->CTRL = 0; //disable counter for initialization
  SysTick->LOAD = period - 1; //counts from period to 0 (so like 4 3 2 1 0 which is 5 numbers when u want 4) so sub 1
  SCB->SHP[1]=(SCB->SHP[1]&(~0xC0000000))|(priority << 30); //set priority, 0xC0000000 is bit 30
  SysTick->VAL = 0; //anything written to VAL clears count
  SysTick->CTRL = 0x07; //enable bits 2, 1, 0 of ctrl aka clksource (2), tickint (1), enable (0)
}

void Sound_Stop(void){
  // either set LOAD to 0 or clear bit 1 in CTRL
  SysTick->CTRL &= ~0x02; //bit 1, val freezes where it is, what's the diff btwn setting load/clearing ctrl bit 1?
  DAC5_Out(0);
}

void Sound_Start(uint32_t period){
    // set reload value
    // write any value to VAL, cause reload
    // write this
    SysTick->LOAD = period - 1;
    SysTick->VAL = 0; //reset/reload counter from Systick->LOAD
    SysTick->CTRL |= 0x02; //resetting bit 1 (tickint) that gets cleared when sound stop
}

// Interrupt service routine!!!!!!! 
// Executed every 12.5ns*(period)
uint32_t sinenumber = 0;
void SysTick_Handler(void){ 
    // write this
    // output one value to DAC
    DAC5_Out(SinWave[sinenumber]);
    sinenumber++;
    if (sinenumber > 31) { //goes through the sine wave array elements 0-31
      sinenumber = 0; //return to start of array
    }
}




