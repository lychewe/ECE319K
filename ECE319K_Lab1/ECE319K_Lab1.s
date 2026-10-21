// ****************** ECE319K_Lab1.s ***************
// Your solution to Lab 1 in assembly code
// Author: Lydia Du
// Last Modified: 1/26/26
// Spring 2026
        .data
        .align 2
// Declare global variables here if needed
// with the .space assembly directive

        .text
        .thumb
        .align 2
        .global EID
EID:    .string "LD28737" // replace ZZZ123 with your EID here

        .global Phase
        .align 2
Phase:  .long 10
// Phase= 0 will display your objective and some of the test cases, 
// Phase= 1 to 5 will run one test case (the ones you have been given)
// Phase= 6 to 7 will run one test case (the inputs you have not been given)
// Phase=10 will run the grader (all cases 1 to 7)
        .global Lab1
// Input: R0 points to the list
// Return: R0 as specified in Lab 1 assignment and terminal window
// According to AAPCS, you must save/restore R4-R7
// If your function calls another function, you must save/restore LR
Lab1: PUSH {R4-R7,LR}
       // your solution goes here

       MOVS R4, #0 // counter

       Loop1:   LDR R1, =EID
                LDR R2, [R0] //R0 is passed with a pointer to the list of students.
                CMP R2, #0 //check for null terminator
                BEQ Finish2

                Comparing: LDR R3, [R1] //ascii chars of my eid
                        LDR R5, [R2] //ascii of comparing eid

                        CMP R3, #0 //null terminator
                        BEQ Finish1

                        CMP R3, R5 
                        BNE NotMatching

                        ADDS R2, #1 //increment pointer for comparing eid
                        ADDS R1, #1 //increment pointer ? for my eid
                
                Finish1: ADDS R0, R4, #0
                         B Done

                NotMatching: ADDS R0, #8 // 2 words
                             ADDS R4, #1
                             B Loop1


        Finish2: LDR R0, =-1
                 

Done:       
      POP  {R4-R7,PC} // return


        .align 2
        .global myClass
myClass: .long pAB123  // pointer to EID
         .long 95      // Score
         .long pXYZ1   // pointer to EID
         .long 96      // Score
         .long pAB5549 // pointer to EID
         .long 94      // Score
         .long 0       // null pointer means end of list
         .long 0
pAB123:  .string "AB123"
pXYZ1:   .string "XYZ1"
pAB5549: .string "AB5549"
        .end
