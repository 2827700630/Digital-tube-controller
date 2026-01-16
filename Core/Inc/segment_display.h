#ifndef SEGMENT_DISPLAY_H
#define SEGMENT_DISPLAY_H

#include "main.h"

#define NUM_DIGITS 11

// 函数声明
void display_digit(uint8_t digit, uint8_t segment_type);
void set_dp(uint8_t state, uint8_t segment_type);
void display_digit_on_channel(uint8_t channel, uint8_t number, uint8_t segment_type);
void display_dp_on_channel(uint8_t channel, uint8_t number, uint8_t segment_type);
void splitNumber(int number, int *digits);//拆分数字

#endif // SEGMENT_DISPLAY_H