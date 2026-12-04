#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "LED.h"
#define D1_MASK (1u<<13)
#define D2_MASK (1u<<31)
void LED_Init(void){
 // LaunchPad_Init powers both GPIO ports. Do not reset either port.
 IOMUX->SECCFG.PINCM[PB13INDEX]=0x81;
 IOMUX->SECCFG.PINCM[PA31INDEX]=0x81;
 GPIOB->DOUTCLR31_0=D1_MASK;
 GPIOA->DOUTCLR31_0=D2_MASK;
 GPIOB->DOE31_0|=D1_MASK;
 GPIOA->DOE31_0|=D2_MASK;
}
void LED_On(uint32_t data){
 if(data&1)GPIOB->DOUTSET31_0=D1_MASK;
 if(data&2)GPIOA->DOUTSET31_0=D2_MASK;
}
void LED_Off(uint32_t data){
 if(data&1)GPIOB->DOUTCLR31_0=D1_MASK;
 if(data&2)GPIOA->DOUTCLR31_0=D2_MASK;
}
void LED_Toggle(uint32_t data){
 if(data&1)GPIOB->DOUTTGL31_0=D1_MASK;
 if(data&2)GPIOA->DOUTTGL31_0=D2_MASK;
}
