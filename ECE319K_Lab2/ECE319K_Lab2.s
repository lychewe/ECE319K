// ****************** ECE319K_Lab2.s ***************
// Your solution to Lab 2 in assembly code
// Author: Lydia Du
// Last Modified: 2/2/26
// ECE319K Spring 2026 (ECE319H students do Lab2H)
// I/O port addresses
    .include "../inc/msp.s"

        .data
        .align 2
// Declare global variables here if needed
// with the .space assembly directive

        .text
        .thumb
        .align 2
        .global EID
EID:    .string "ld28737" // replace ZZZ123 with your EID here
        .align 2

array:  .long 25, 45, 60, 85, 0

// this allow your Lab2 programs to the Lab2 grader
        .global Lab2Grader
// this allow the Lab2 grader to call your Lab2 program
        .global Lab2
// these two allow your Lab2 programs to all your Lab3 solutions
        .global Debug_Init
        .global Dump

// Switch input: PB2 PB1 or PB0, depending on EID
// LED output:   PB18 PB17 or PB16, depending on EID
// logic analyzer pins PB18 PB17 PB16 PB2 PB1 PB0
// analog scope pin PB20

Lab2:
// Initially the main program will
//   set bus clock at 80 MHz,
//   reset and power enable both Port A and Port B
// Lab2Grader will
//   configure interrupts  on TIMERG0 for grader or TIMERG7 for TExaS
//   initialize ADC0 PB20 for scope,
//   initialize UART0 for grader or TExaS
     MOVS R0,#3
// 0 for info,
// 1 debug with logic analyzer,
// 2 debug with scope,
// 3 debug without scope or logic analyzer
// 10 for grade
     BL   Lab2Grader
     BL   Debug_Init // your Lab3 (ignore this line while doing Lab 2)
     BL   Lab2Init


reset:  LDR R4, =array

loop:
     BL LED_ON
     BL Dump
     LDR R0, [R4]
     BL delay
     BL LED_OFF
     BL Dump
     LDR R0, [R4]
     MOVS R1, #100
     SUBS R0, R1, R0
     BL delay 

     LDR R0, =GPIOB_DIN31_0
     LDR R1, [R0]
     LDR R2, =0x2
     ANDS R1, R1, R2 // masking for bit 1
     CMP R1, #0 // checking the input
     BEQ loop

pressedbutton: 
     LDR R0, =GPIOB_DIN31_0
     LDR R1, [R0]
     LDR R2, =0x2
     ANDS R1, R1, R2
     CMP R1, #0
     BNE pressedbutton

     ADDS R4, R4, #4 // traverse array
     LDR R5, [R4]
     CMP R5, #0 // end of array
     BEQ reset

     B    loop

// make switch an input, LED an output
// PortB is already reset and powered
// Set IOMUX for your input and output
// Set GPIOB_DOE31_0 for your output (be friendly)
Lab2Init:
// ***do not reset/power Port A or Port B, already done****
   
   // pb16 initialization
   LDR R0, =IOMUXPB16
   MOVS R1, 0x81
   STR R1, [R0]

   // pb1 initialization
   LDR R0, =IOMUXPB1
   LDR R1, =0x00040081
   STR R1, [R0]

   // set pb16 as output
   LDR R0, =GPIOB_DOE31_0
   LDR R1, [R0]
   LDR R2, =0x10000 //set bit 16
   ORRS R1, R1, R2
   STR R1, [R0]

   BX   LR

LED_ON: 
   PUSH {R4-R7, LR}
   LDR R0, =GPIOB_DOUT31_0
   LDR R1, [R0]
   LDR R2, =0x10000
   ORRS R1, R1, R2
   STR R1, [R0]
   POP {R4-R7, PC}

LED_OFF: 
   PUSH {R4-R7, LR}
   LDR R0, =GPIOB_DOUT31_0
   LDR R1, [R0]
   LDR R2, =0x10000
   BICS R1, R1, R2
   STR R1, [R0]
   POP {R4-R7, PC}


delay: //r0 has duty cycle percentage
   PUSH {R4-R7, LR}
   LDR R1, =4000
   MULS R0, R0, R1
   
dloop: 
   SUBS R0, R0, #1
   NOP
   BNE dloop
   POP {R4-R7, PC}


   .end
