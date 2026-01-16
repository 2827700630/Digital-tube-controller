#ifndef NONGLI_H
#define NONGLI_H

#include <stdint.h>

typedef struct
{
    int year;
    int month;
    int day;
    int is_leap;
} lunar_t;


int lunarLeapMonth(int y);
int lunarMonthDays(int y, int m);
int lunarLeapMonthDays(int y);
int lunarSpringDate(int y, int *solar_m, int *solar_d);
int toLunar(int year, int month, int day, lunar_t *lunar);
void gz_sx(int year);
void nongli(int year, int month, int day,lunar_t *lunar);

#endif // NONGLI_H