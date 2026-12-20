#ifndef ELECTRICITY_H
#define ELECTRICITY_H

#include <stdio.h>

#define MAX_CONSUMERS 50
#define MAX_MONTHS 12

typedef union
{
    char digitalID[20];
    char conventionalID[20];
} MeterID;

typedef struct
{
    int month;
    float previousReading;
    float currentReading;
    float units;
} MeterReading;

typedef struct
{
    float totalUnits;
    float totalBill;
} ElectricityBill;

typedef struct
{
    int consumerID;
    char name[50];
    int meterType;
    MeterID meter;
    MeterReading readings[MAX_MONTHS];
    int readingCount;
    ElectricityBill bill;
} Consumer;

/* Function declarations */

void registerConsumer(void);
void calculateUnits(Consumer *c);
void calculateBill(Consumer *c);
void generateReport(void);

extern double RATE1;
extern double RATE2;
extern double RATE3;
extern double HIGH_CONSUMPTION_LIMIT;
#endif
