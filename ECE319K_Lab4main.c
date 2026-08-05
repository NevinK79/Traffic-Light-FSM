/* ECE319K_Lab4main.c
 * Traffic light FSM
 * ECE319H students must use pointers for next state
 * ECE319K students can use indices or pointers for next state
 * Put your names here or look silly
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
const char EID1[] = "NBK424"; //  ;replace abc123 with your EID
// Hint implement Traffic_Out before creating the struct, make struct match your Traffic_Out

// initialize all 6 LED outputs and 3 switch inputs
// assumes LaunchPad_Init resets and powers A and B
void Traffic_Init(void){ // assumes LaunchPad_Init resets and powers A and B
 // write this 
 IOMUX->SECCFG.PINCM[PB17INDEX] = (uint32_t)0x00040081;
 IOMUX->SECCFG.PINCM[PB16INDEX] = (uint32_t)0x00040081;
 IOMUX->SECCFG.PINCM[PB15INDEX] = (uint32_t)0x00040081;

 IOMUX->SECCFG.PINCM[PB2INDEX] = (uint32_t)0x00000081;
 IOMUX->SECCFG.PINCM[PB1INDEX] = (uint32_t)(0x00000081);
 IOMUX->SECCFG.PINCM[PB0INDEX] = (uint32_t)(0x00000081);

 IOMUX->SECCFG.PINCM[PB8INDEX] = (uint32_t)(0x00000081);
 IOMUX->SECCFG.PINCM[PB7INDEX] = (uint32_t)(0x00000081);
 IOMUX->SECCFG.PINCM[PB6INDEX] = (uint32_t)(0x00000081);


 GPIOB->DOE31_0 |= (1<<2);
 GPIOB->DOE31_0 |= (1<<1);
 GPIOB->DOE31_0 |= (1);

 GPIOB->DOE31_0 |= (1<<8);
 GPIOB->DOE31_0 |= (1<<7);
 GPIOB->DOE31_0 |= (1<<6);
  
}
/* Activate LEDs
* Inputs: west is 3-bit value to three east/west LEDs
*         south is 3-bit value to three north/south LEDs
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
uint32_t out = GPIOB->DOUT31_0;
out &= (~(7<<6));
out &= (~(7));
out &= ~((3<<26)|(1<<22));

out |=(west<<6);

out |= (south);

if(walk == 0)
{
out &= ~(1<<22);
out &= ~(1<<26);
out &= ~(1<<27);
}
if(walk & 1)
{
out |= (1<<22);
}
if(walk & 2)
{
out |= (1<<26);  
}
if(walk & 4)
{
out |= (1<<27);
}

GPIOB->DOUT31_0 = out;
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
    return ((GPIOB->DIN31_0&(7<<15))>>15);

}
typedef struct State{
  uint32_t west;
  uint32_t south;
  uint32_t walk;
  uint32_t time;
  const struct State* next[8];
}state_t;

#define goS &FSM[0]
#define slowS &FSM[1]
#define alls1 &FSM[2]
#define white &FSM[3]
#define red1 &FSM[4]
#define off1 &FSM[5]
#define red2 &FSM[6]
#define off2 &FSM[7]
#define red3 &FSM[8]
#define alls2 &FSM[9]
#define goW &FSM[10]
#define slowW &FSM[11]
#define alls3 &FSM[12]

const state_t FSM[13] = 
{
  {4,1,2, 2000, {goS, slowS, goS, slowS, slowS, slowS, slowS, slowS}},
  {4,2,2, 500, {alls1, alls1, alls1, alls1, alls1, alls1, alls1, alls1}},
  {4,4,2, 500, {goS, goW, goS, goW, white, white, white, white}},
  {4,4,7, 2000, {red1, red1, red1, red1, red1, red1, red1, red1}},
  {4,4,2, 500, {off1, off1, off1, off1, off1, off1, off1, off1}},
  {4,4,0, 500, {red2, red2, red2, red2, red2, red2, red2, red2}},
  {4,4,2, 500, {off2, off2, off2, off2, off2, off2, off2, off2}},
  {4,4,0, 500, {red3, red3, red3, red3, red3, red3, red3, red3}},
  {4,4,2, 500, {alls2, alls2, alls2, alls2, alls2, alls2, alls2, alls2}},
  {4,4,2, 500, {goW, goW, goS, goW, white, goW, goS, goW}},
  {1,4,2, 2000, {goW, goW, slowW, slowW, slowW, slowW, slowW, slowW}},
  {2,4,2, 500, {alls3, alls3, alls3, alls3, alls3, alls3, alls3, alls3}},
  {4,4,2, 500, {goS, goW, goS, goS, white, white, goS, goS}}
};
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
  SysTick_Init();
  Debug_Init();
  if((GPIOB->DOE31_0 & 0x20)==0){
    UART_OutString("access to GPIOB->DOE31_0 should be friendly.\n\r");
  }
  UART_Init();
  UART_OutString("Lab 4, Spring 2026, Step 1. Debug LEDs\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  while(1){
    // write code to test your Traffic_Out
    Traffic_Out(4,1,2);
    Debug_Dump(1);
    Traffic_Out(4,2,2);
    Debug_Dump(2);
    Traffic_Out(4,4,2);
    Debug_Dump(3);
    Traffic_Out(4,4,7);
    Debug_Dump(4);
    Traffic_Out(4,4,2);
    Debug_Dump(5);
    Traffic_Out(4,4,0);
    Debug_Dump(6);
    Traffic_Out(4,4,2);
    Debug_Dump(7);
    Traffic_Out(4,4,0);
    Debug_Dump(8);
    Traffic_Out(4,4,2);
    Debug_Dump(9);
    Traffic_Out(4,4,2);
    Debug_Dump(10);
    Traffic_Out(1,4,2);
    Debug_Dump(11);
    Traffic_Out(2,4,2);
    Debug_Dump(12);
    Traffic_Out(4,4,2);
    Debug_Dump(13);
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
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 4, Spring 2026, Step 3. Debug FSM cycle\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
// initialize your FSM
  SysTick_Init();   // Initialize SysTick for software waits
const state_t* initial = goS;
  while(1){
      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      // 2) wait depending on state
      // 3) hard code this so input always shows all switches pressed
      // 4) next depends on state and input
      Traffic_Out(initial->west, initial->south, initial->walk);
      Debug_Dump(((initial-FSM+1)<<24)|((initial->west)<<16)|((initial->south)<<8)|((initial->walk)));
      SysTick_Wait10ms((initial->time)/10);

      initial = initial->next[7];


  }
}
// use main5 to grade
int main(void){// main5
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init(); // execute this line before your code
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
// initialize your FSM
  SysTick_Init();   // Initialize SysTick for software waits
  // initialize your FSM
  const state_t* initial = goS;
  Lab4Grader(1); // activate UART, grader and interrupts
  while(1){
      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      // 2) wait depending on state
      // 3) input from switches
      // 4) next depends on state and input
      Traffic_Out(initial->west, initial->south, initial->walk);
      Debug_Dump(((initial-FSM+1)<<24)|((initial->west)<<16)|((initial->south)<<8)|((initial->walk)));
      SysTick_Wait10ms((initial->time)/10);
      uint32_t input = Traffic_In();

      initial = initial->next[input];
  }
}

