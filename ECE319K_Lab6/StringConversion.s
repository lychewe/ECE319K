// StringConversion.s
// Student names: Lydia Du, Keerthi Chandran
// Last modification date: 3/9/26
// Runs on any Cortex M0
// ECE319K lab 6 number to string conversion
//
// You write udivby10 and Dec2String
     .data
     .align 2
// no globals allowed for Lab 6
    .global OutChar    // virtual output device
    .global OutDec     // your Lab 6 function
    .global Test_udivby10

    .text
    .align 2
// **test of udivby10**
// since udivby10 is not AAPCS compliant, we must test it in assembly
Test_udivby10:
    PUSH {LR}

    MOVS R0,#123
    BL   udivby10
// put a breakpoint here
// R0 should equal 12 (0x0C)
// R1 should equal 3

    LDR R0,=12345
    BL   udivby10
// put a breakpoint here
// R0 should equal 1234 (0x4D2)
// R1 should equal 5

    MOVS R0,#0
    BL   udivby10
// put a breakpoint here
// R0 should equal 0
// R1 should equal 0
    POP {PC}

// ****************************************************
// divisor=10
// Inputs: R0 is 16-bit dividend
// quotient*10 + remainder = dividend
// Output: R0 is 16-bit quotient=dividend/10
//         R1 is 16-bit remainder=dividend%10 (modulus)
// not AAPCS compliant because it returns two values
udivby10: //similar to long division 
   PUSH {R4-R7, LR}
// write this
      LDR R4, =0x00010000 //bit 16 mask, R4 used to write the quotient largest to smallest bit
      MOVS R2, #0 //quotient
      MOVS R3, #16 //loop counter
      MOVS R5, #10 //divisor
      LSLS R5, #15 //move divisor up to align w dividend msb
loop: LSRS R4, R4, #1
      CMP R0, R5
      BLO next
      SUBS R0, R0, R5
      ORRS R2, R2, R4 //writing the quotient
next: LSRS R5, R5, #1
      SUBS R3, R3, #1
      BNE loop
      MOVS R1, R0 //remainder
      MOVS R0, R2 //quotient
   POP  {R4-R7, PC}

  
//-----------------------OutDec-----------------------
// Convert a 16-bit number into unsigned decimal format
// Call the function OutChar to output each character
// You will call OutChar 1 to 5 times
// OutChar does not do actual output, OutChar does virtual output used by the grader
// Input: R0 (call by value) 16-bit unsigned number
// Output: none
// Invariables: This function must not permanently modify registers R4 to R11
.equ i, 0 //binding, store value 0x30 here (to add to remainder to get ascii val)
.equ digit, 4 //digits to pop (counter), also binding
OutDec:
   PUSH {R4-R7, LR} //r7 is frame pointer
// write this 
   SUB SP, SP, #8 //since i and digit are 32 bits, 2 * 4 bytes allocation
   MOV R7, SP //frame pointer
   MOVS R4, #0x30
   STR R4, [R7, #i] //anything like this is access
   MOVS R4, #0 //starts with 0 digits on the stack
   STR R4, [R7, #digit] //access
outdecloop: 
   BL udivby10
   LDR R4, [R7, #i] //R4 = 0x30, access
   ADDS R4, R4, R1 //adding 0x30 to r1 aka the remainder (output from udivby10)
   PUSH {R4}
   LDR R4, [R7, #digit] //access
   ADDS R4, R4, #1 //incr digits to count for amt on stack
   STR R4, [R7, #digit] //access
   CMP R0, #0 //check quotient, keep going through udivby10 to get single digits to put onto stack
   BEQ outdecnext
   B outdecloop
outdecnext:
   LDR R4, [R7, #digit] //access
   CMP R4, #0 
   BEQ done
   POP {R0}
   BL OutChar
   SUBS R4, R4, #1
   STR R4, [R7, #digit] //access
   B outdecnext
done: 
   ADD SP, SP, #8 //deallocation
   POP  {R4-R7, PC}
// * * * * * * * * End of OutDec * * * * * * * *

// ECE319H recursive version
// Call the function OutChar to output each character
// You will call OutChar 1 to 5 times
// Input: R0 (call by value) 16-bit unsigned number
// Output: none
// Invariables: This function must not permanently modify registers R4 to R11

OutDec2:
   PUSH {LR}
// write this

   POP  {PC}



     .end
