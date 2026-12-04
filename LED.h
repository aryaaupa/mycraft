#ifndef MYCRAFT_LED_H
#define MYCRAFT_LED_H
#include <stdint.h>
// Bit 0 selects D1 (PB13); bit 1 selects D2 (PA31). Active high.
void LED_Init(void);
void LED_On(uint32_t data);
void LED_Off(uint32_t data);
void LED_Toggle(uint32_t data);
#endif
