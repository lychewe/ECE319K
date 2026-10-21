/* ECE319K_Lab4main.c
 * Traffic light FSM
 * ECE319H students must use pointers for next state
 * ECE319K students can use indices or pointers for next state
 * Lydia Du
  */

#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "../inc/Clock.h"
#include "../inc/UART.h"
#include "../inc/Timer.h"
#include "../inc/Dump.h"  // student's Lab 3
#include <stdio.h>
#include <string.h>
// put your EID in the next line
const char EID1[] = "ld28737"; //  ;replace abc123 with your EID
// Hint implement Traffic_Out before creating the struct, make struct match your Traffic_Out

struct State { 
  uint32_t west;
  uint32_t south;
  uint32_t walk;
  uint32_t time;
  uint32_t next[8]; //2^3 combos INPUT
};

typedef const struct State StateType;

//states as array element
#define greensouth 0 //element 0
#define yellowsouth 1
#define allredsouth 2
#define greenwest 3
#define yellowwest 4
#define allredwest 5
#define goped 6
#define warnped1 7
#define warnped2 8
#define warnped3 9
#define warnped4 10
#define warnped5 11
#define allpedred 12

//time, systick is 10ms
#define greentime 100 //1s
#define yellowtime 50 //0.5s
#define redtime 50 //0.5s
#define walktime 100 //1s
#define pedwarntime 40 //0.4s

//light color
#define green 1 //bit 0
#define yellow 2 //bit 1
#define red 4 //bit 2
#define white 0x0C400000 //bit 22, 26, 27 all 1
#define pedred 0x04000000 //bit 26 1 to set red color

StateType FSM[13] = { //west, south, ped aka walk, time, next
  {red, green, pedred, greentime, {greensouth, yellowsouth, greensouth, yellowsouth, yellowsouth, yellowsouth, yellowsouth, yellowsouth}}, //array element 0 = greensouth
  {red, yellow, pedred, yellowtime, {allredsouth, allredsouth, allredsouth, allredsouth, allredsouth, allredsouth, allredsouth, allredsouth}}, //yellowsouth
  {red, red, pedred, redtime, {greensouth, greenwest, greensouth, greenwest, goped, goped, goped, goped}}, //allredsouth
  {green, red, pedred, greentime, {greenwest, greenwest, yellowwest, yellowwest, yellowwest, yellowwest, yellowwest, yellowwest}},//greenwest
  {yellow, red, pedred, yellowtime, {allredwest, allredwest, allredwest, allredwest, allredwest, allredwest, allredwest, allredwest}}, //yellowwest
  {red, red, pedred, redtime, {greenwest, greenwest, greensouth, greensouth, goped, goped, greensouth, greensouth}}, //allredwest
  {red, red, white, walktime, {goped, warnped1, warnped1, warnped1, goped, warnped1, warnped1, warnped1}}, //goped
  {red, red, pedred, pedwarntime, {warnped2, warnped2, warnped2, warnped2, warnped2, warnped2, warnped2, warnped2}}, //warnped1
  {red, red, 0, pedwarntime, {warnped3, warnped3, warnped3, warnped3, warnped3, warnped3, warnped3, warnped3}}, //warnped2
  {red, red, pedred, pedwarntime, {warnped4, warnped4, warnped4, warnped4, warnped4, warnped4, warnped4, warnped4}}, //warnped3
  {red, red, 0, pedwarntime, {warnped5, warnped5, warnped5, warnped5, warnped5, warnped5, warnped5, warnped5}}, //warnped4
  {red, red, pedred, pedwarntime, {allpedred, allpedred, allpedred, allpedred, allpedred, allpedred, allpedred, allpedred}}, //warnped5
  {red, red, pedred, redtime, {goped, greenwest, greensouth, greenwest, goped, greenwest, greensouth, greenwest}} //allpedred
};

// initialize all 6 LED outputs and 3 switch inputs
// assumes LaunchPad_Init resets and powers A and B
void Traffic_Init(void){ // assumes LaunchPad_Init resets and powers A and B
 // write this 
  IOMUX->SECCFG.PINCM[PB0INDEX] = 0x81; //south green
  IOMUX->SECCFG.PINCM[PB1INDEX] = 0x81; //south yellow
  IOMUX->SECCFG.PINCM[PB2INDEX] = 0x81; //south red
  IOMUX->SECCFG.PINCM[PB6INDEX] = 0x81; //west green
  IOMUX->SECCFG.PINCM[PB7INDEX] = 0x81; //west yellow
  IOMUX->SECCFG.PINCM[PB8INDEX] = 0x81; //west red

  GPIOB->DOE31_0 |= 0x1C7;

  IOMUX->SECCFG.PINCM[PB15INDEX] = 0x40081; //west switch
  IOMUX->SECCFG.PINCM[PB16INDEX] = 0x40081; //south
  IOMUX->SECCFG.PINCM[PB17INDEX] = 0x40081; //walk
}

/* Activate LEDs
* Inputs: west is 3-bit value to three east/west LEDs, pb 6, 7, 8
*         south is 3-bit value to three north/south LEDs, pb 0, 1, 2
*         walk is 3-bit value to 3-color positive logic LED on PB22,PB26,PB27
* Output: none
* - west =1 sets west green
* - west =2 sets west yellow
* - west =4 sets west red
* - south =1 sets south green
* - south =2 sets south yellow
* - south =4 sets south red
* - walk=0 to turn off LED
* - walk bit 22 sets blue color
* - walk bit 26 sets red color
* - walk bit 27 sets green color
* Feel free to change this. But, if you change the way it works, change the test programs too
* Be friendly*/
void Traffic_Out(uint32_t west, uint32_t south, uint32_t walk){
  uint32_t mask = 0x0C4001C7; //mask incl pedestrian stuff
  GPIOB->DOUT31_0 &= (~mask); //clear old traffic/ped output
  GPIOB->DOUT31_0 |= (west & 0x07) << 6;
  GPIOB->DOUT31_0 |= (south & 0x07);
  GPIOB->DOUT31_0 |= (walk & 0x0C400000); //bits 22, 26, 27
}

/* Read sensors
 * Input: none
 * Output: sensor values
 * - bit 0 is west car sensor
 * - bit 1 is south car sensor
 * - bit 2 is walk people sensor
* Feel free to change this. But, if you change the way it works, change the test programs too
 */
uint32_t Traffic_In(void){
    return (GPIOB->DIN31_0 & 0x38000) >> 15; //pb15, 16, 17
}
// use main1 to determine Lab4 assignment
void Lab4Grader(int mode);
void Grader_Init(void);
int main1(void){ // main1
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Lab4Grader(0); // print assignment, no grading
  while(1){
  }
}
// use main2 to debug LED outputs
// at this point in ECE319K you need to be writing your own test functions
// modify this program so it tests your Traffic_Out  function
int main2(void){ // main2
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init(); // execute this line before your code
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
  Debug_Init();
  if((GPIOB->DOE31_0 & 0x20)==0){
    UART_OutString("access to GPIOB->DOE31_0 should be friendly.\n\r");
  }
  UART_Init();
  UART_OutString("Lab 4, Spring 2026, Step 1. Debug LEDs\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  while(1){
    // write code to test your Traffic_Out
    Traffic_Out(0, 1, 0); //south green
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(0, 2, 0); //yellow
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(0, 4, 0); //red
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(1, 0, 0); //west green
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(2, 0, 0); //west yellow
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(4, 0, 0); //red
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(0, 0, (0x0C400000)); //white
    Debug_Dump(GPIOB->DOUT31_0);
    Traffic_Out(0, 0, (1<<26)); //red
    Debug_Dump(GPIOB->DOUT31_0);

    if((GPIOB->DOUT31_0&0x20) == 0){
      UART_OutString("DOUT not friendly\n\r");
    }
  }
}
// use main3 to debug the three input switches
// at this point in ECE319K you need to be writing your own test functions
// modify this program so it tests your Traffic_In  function
int main3(void){ // main3
  uint32_t last=0,now;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Traffic_Init(); // your Lab 4 initialization
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 4, Spring 2026, Step 2. Debug switches\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  while(1){
    now = Traffic_In(); // Your Lab4 input
    if(now != last){ // change
      UART_OutString("Switch= 0x"); UART_OutUHex(now); UART_OutString("\n\r");
      Debug_Dump(now);
    }
    last = now;
    Clock_Delay(800000); // 10ms, to debounce switch
  }
}
// use main4 to debug using your dump
// proving your machine cycles through all states
int main4(void){// main4
  uint32_t input;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
 // set initial state
 uint8_t curState = greensouth;
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 4, Spring 2026, Step 3. Debug FSM cycle\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
// initialize your FSM
  SysTick_Init();   // Initialize SysTick for software waits

  while(1){
      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      Traffic_Out(FSM[curState].west, FSM[curState].south, FSM[curState].walk);
      Debug_Dump((curState << 24) | (FSM[curState].west  << 16) | (FSM[curState].south <<  8) | ((FSM[curState].walk >> 20) & 0xFF)); //compress walk bits for display
      // dump: bits 31-24=state, 23-16=west, 15-8=south, 7-0=walk(low byte)
      // 2) wait depending on state
      SysTick_Wait10ms(FSM[curState].time);
      // 3) hard code this so input always shows all switches pressed
      input = 7;
      // 4) next depends on state and input
      curState = FSM[curState].next[input];
  }
}
// use main5 to grade
int main(void){// main5
  uint32_t input;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init(); // execute this line before your code
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
// initialize your FSM
  uint8_t curState = greensouth;
  SysTick_Init();   // Initialize SysTick for software waits
  // initialize your FSM
  Lab4Grader(1); // activate UART, grader and interrupts
  while(1){
      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      Traffic_Out(FSM[curState].west, FSM[curState].south, FSM[curState].walk);
      Debug_Dump((curState << 24) | (FSM[curState].west  << 16) | (FSM[curState].south <<  8) | ((FSM[curState].walk >> 20) & 0xFF));
      // 2) wait depending on state
      SysTick_Wait10ms(FSM[curState].time);
      // 3) input from switches
      input = Traffic_In();
      // 4) next depends on state and input
      curState = FSM[curState].next[input];
  }
}

