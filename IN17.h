#ifndef IN17_H
#define IN17_H

#include <stdint.h>
#include <stdbool.h>

#define DISPLAY_ADDR_1 0x20
#define DISPLAY_ADDR_2 0x21
#define MAX_DISPLAY_NUMBER 9999

void IN17_init(void);

void IN17_number(uint16_t number);

void IN17_digit(uint8_t position, uint8_t digit);

void IN17_digits(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4);

void IN17_clear(void);

void IN17_test(void);

#endif
