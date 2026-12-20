#include "electricity.h"
#include <string.h>

/* Consumer records */
Consumer consumers[MAX_CONSUMERS];

static int consumerCount = 0;

/* Function declarations */
void displayMenu(void);
void saveRecords(void);
void loadRecords(void);
Consumer *findConsumer(int id);
void recordMeterReading(void);
void generateReport(void);

void registerConsumer(void)
{
    Consumer *c;

    if (consumerCount >= MAX_CONSUMERS)
    {
        printf("\nConsumer limit reached!\n");
        return;
    }

    c = &consumers[consumerCount];

    printf("\nEnter Consumer ID: ");
    scanf("%d", &c->consumerID);

    printf("Enter Consumer Name: ");
    scanf(" %[^\n]", c->name);

    printf("Select Meter Type (1-Digital, 2-Conventional): ");
    scanf("%d", &c->meterType);

    if (c->meterType == 1)
    {
        printf("Enter Digital Meter ID: ");
        scanf("%19s", c->meter.digitalID);
    }
    else if (c->meterType == 2)
    {
        printf("Enter Conventional Meter ID: ");
        scanf("%19s", c->meter.conventionalID);
    }
    else
    {
        printf("Invalid meter type!\n");
        return;
    }

    c->readingCount = 0;
    c->bill.totalUnits = 0;
    c->bill.totalBill = 0;

    consumerCount++;

    printf("\nConsumer registered successfully!\n");
}

void calculateUnits(Consumer *c)
{
    int i;

    if (c->readingCount == 0)
    {
        printf("\nNo meter readings available!\n");
        return;
    }

    for (i = 0; i < c->readingCount; i++)
    {
        c->readings[i].units = c->readings[i].currentReading - c->readings[i].previousReading;
        
        printf("Month %d: %.2f units\n", c->readings[i].month, c->readings[i].units);
    }

    printf("\nElectricity units calculated successfully!\n");
}

void calculateBill(Consumer *c)
{
    int i;
    double units, bill;

    c->bill.totalUnits = 0;
    c->bill.totalBill = 0;

    for (i = 0; i < c->readingCount; i++)
    {
        units = c->readings[i].units;

        if (units <= 100)
            bill = units * RATE1;
        else if (units <= 200)
            bill = (100 * RATE1) + ((units - 100) * RATE2);
        else
            bill = (100 * RATE1) + (100 * RATE2) + ((units - 200) * RATE3);

        c->bill.totalUnits += units;
        c->bill.totalBill += bill;
    }

    printf("\nTotal Units: %.2lf\n", c->bill.totalUnits);
    printf("Total Electricity Bill: Rs. %.2lf\n", c->bill.totalBill);
}

Consumer *findConsumer(int id)
{
    int i;

    for (i = 0; i < consumerCount; i++)
    {
        if (consumers[i].consumerID == id)
        {
            return &consumers[i];
        }
    }

    return NULL;
}

void recordMeterReading(void)
{
    int id, i, month;
    Consumer *c;

    printf("\nEnter Consumer ID: ");
    scanf("%d", &id);

    c = findConsumer(id);

    if (c == NULL)
    {
        printf("\nConsumer not found!\n");
        return;
    }

    if (c->readingCount >= MAX_MONTHS)
    {
        printf("\nMaximum monthly readings reached!\n");
        return;
    }

    printf("Enter Month Number (1-12): ");
    scanf("%d", &month);

    if (month < 1 || month > 12)
    {
        printf("\nInvalid month!\n");
        return;
    }

    for (i = 0; i < c->readingCount; i++)
    {
        if (c->readings[i].month == month)
        {
            printf("\nReading already exists for this month!\n");
            return;
        }
    }

    printf("Enter Previous Meter Reading: ");
    scanf("%f", &c->readings[c->readingCount].previousReading);

    printf("Enter Current Meter Reading: ");
    scanf("%f", &c->readings[c->readingCount].currentReading);

    if (c->readings[c->readingCount].previousReading < 0 || c->readings[c->readingCount].currentReading < c->readings[c->readingCount].previousReading)
    {
        printf("\nInvalid meter readings!\n");
        return;
    }

    c->readings[c->readingCount].month = month;
    c->readings[c->readingCount].units = c->readings[c->readingCount].currentReading - c->readings[c->readingCount].previousReading;
    c->readingCount++;
    printf("\nMeter reading recorded successfully!\n");
}

void generateReport(void)
{
    int i, j;

    if (consumerCount == 0)
    {
        printf("\nNo consumers registered!\n");
        return;
    }

    printf("\n========== ELECTRICITY REPORT ==========\n");

    for (i = 0; i < consumerCount; i++)
    {
        printf("\nConsumer ID: %d", consumers[i].consumerID);
        printf("\nConsumer Name: %s", consumers[i].name);

        printf("\nTotal Monthly Readings: %d", consumers[i].readingCount);

        for (j = 0; j < consumers[i].readingCount; j++)
        {
            printf("\nMonth: %d", consumers[i].readings[j].month);
            printf("\nUnits Consumed: %.2f",  consumers[i].readings[j].units);
        }

        printf("\nTotal Units: %.2f",consumers[i].bill.totalUnits);

        printf("\nTotal Bill: Rs. %.2f\n",  consumers[i].bill.totalBill);

        if (consumers[i].bill.totalUnits > HIGH_CONSUMPTION_LIMIT)
        {
            printf("WARNING: High electricity consumption!\n");
        }

        printf("----------------------------------------\n");
    }
}

void displayMenu(void)
{
    printf("\n========== ELECTRICITY BILLING SYSTEM ==========\n");
    printf("1. Register Consumer\n");
    printf("2. Record Meter Reading\n");
    printf("3. Calculate Electricity Units\n");
    printf("4. Calculate Electricity Bill\n");
    printf("5. Generate Consumer Report\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int choice, id;
    Consumer *c;
    loadRecords();
    
    do
    {
        displayMenu();
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                registerConsumer();
                break;

            case 2:
                recordMeterReading();
                break;

            case 3:
                printf("\nEnter Consumer ID: ");
                scanf("%d", &id);

                c = findConsumer(id);

                if (c != NULL)
                    calculateUnits(c);
                else
                    printf("\nConsumer not found!\n");
                break;

            case 4:
                printf("\nEnter Consumer ID: ");
                scanf("%d", &id);
                 c = findConsumer(id);
                if (c != NULL)
                    calculateBill(c);
                else
                    printf("\nConsumer not found!\n");
                break;

            case 5:
            	for (int i=0; i<consumerCount; i++)
            	{
            		calculateBill(&consumers[i]);
				}
				
                generateReport();
                break;

            case 6:
            	saveRecords();
                printf("\nExiting Electricity Billing System...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}

void saveRecords(void)
{
    FILE *fp;
    int i;

    fp = fopen("consumers.dat", "wb");

    if (fp == NULL)
    {
        printf("\nUnable to save records!\n");
        return;
    }

    for (i = 0; i < consumerCount; i++)
    {
        fwrite(&consumers[i], sizeof(Consumer), 1, fp);
    }
    fclose(fp);
    printf("\nRecords saved successfully!\n");
}

void loadRecords(void)
{
    FILE *fp;

    fp = fopen("consumers.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    consumerCount = 0;

    while (consumerCount < MAX_CONSUMERS &&
           fread(&consumers[consumerCount],
                 sizeof(Consumer), 1, fp) == 1)
    {
        consumerCount++;
    }
    fclose(fp);
    printf("\nRecords loaded successfully!\n");
}


