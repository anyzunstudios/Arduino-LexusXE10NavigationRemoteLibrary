#pragma once
#include <stdint.h>
#define HIGH 1
#define INPUT 0
#define CHANGE 2
#define NOT_AN_INTERRUPT -1
int digitalPinToInterrupt(uint8_t pin);
int digitalRead(uint8_t pin);
uint32_t micros();
void pinMode(uint8_t pin,int mode);
void attachInterrupt(int irq,void (*callback)(),int mode);
void detachInterrupt(int irq);
void noInterrupts();
void interrupts();
