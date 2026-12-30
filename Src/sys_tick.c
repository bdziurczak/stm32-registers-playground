#include "sys_tick.h"

static volatile uint32_t Tick;
void SysTick_Handler() { Tick++; }
uint32_t GetSystemTick() { return Tick; }
