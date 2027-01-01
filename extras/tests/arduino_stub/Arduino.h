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
#if defined(ARDUINO_ARCH_ESP32)
// Host-only API stand-ins: exercise the ESP32 conditional branches without
// pretending to model actual interrupts, FreeRTOS locking or GPIO timing.
#define ARDUINO_ISR_ATTR
using portMUX_TYPE=int;
#define portMUX_INITIALIZER_UNLOCKED 0
inline void portENTER_CRITICAL(portMUX_TYPE*) {}
inline void portEXIT_CRITICAL(portMUX_TYPE*) {}
inline void portENTER_CRITICAL_ISR(portMUX_TYPE*) {}
inline void portEXIT_CRITICAL_ISR(portMUX_TYPE*) {}
#endif
