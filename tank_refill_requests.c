#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int pqTank[SIZE];
char pqZone[SIZE];
int pqPriority[SIZE];
int pqCount = 0;

char priorityName[4][15] =
{
    "",
    "Critical",
    "Moderate",
    "Low"
};

void addSupplyLog(int tankId);
void addAlertLog(int tankID, const char message[]);

/* defined in zone_wise_tanks.c */
char readZone();
int registerTank(int tankID, char zoneID);

int readNumber()
{
    char input[50];
    char *end;
    long number;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return -1;

    number = strtol(input, &end, 10);

    if (end == input || (*end != '\n' && *end != '\0'))
        return -1;

    return (int)number;
}

void addRefillRequest()
{
    int tankID, priority;
    int i, status;
    char zoneID;
    char alertMessage[100];

    if (pqCount == SIZE)
    {
        printf("Refill request queue is full.\n");
        return;
    }

    printf("Enter Zone ID: ");
    zoneID = readZone();

    if (zoneID == 0)
    {
        printf("Invalid Zone ID. Please enter a letter from A to Z.\n");
        return;
    }

    printf("Enter Tank ID: ");
    tankID = readNumber();

    if (tankID <= 0)
    {
        printf("Invalid Tank ID. Please enter a positive ID.\n");
        return;
    }

    printf("\nSelect Priority:\n");
    printf("1. Critical\n");
    printf("2. Moderate\n");
    printf("3. Low\n");

    printf("Enter Priority: ");
    priority = readNumber();

    if (priority < 1 || priority > 3)
    {
        printf("Invalid Priority. Please select 1, 2 or 3.\n");
        return;
    }

    /* Record the tank in its zone (BST) if it is not already there */
    status = registerTank(tankID, zoneID);

    if (status == -1)
        return;

    if (status == 1)
        printf("Tank ID %d registered in Zone %c.\n", tankID, zoneID);

    i = pqCount - 1;

    while (i >= 0 && pqPriority[i] > priority)
    {
        pqTank[i + 1] = pqTank[i];
        pqZone[i + 1] = pqZone[i];
        pqPriority[i + 1] = pqPriority[i];
        i--;
    }

    pqTank[i + 1] = tankID;
    pqZone[i + 1] = zoneID;
    pqPriority[i + 1] = priority;

    pqCount++;

    printf("Refill request for Tank ID %d (Zone %c) added successfully.\n",
           tankID, zoneID);

    if (priority == 1)
    {
        sprintf(alertMessage,
                "Critical refill request received (Zone %c).", zoneID);
        addAlertLog(tankID, alertMessage);
        printf("Alert generated for Tank ID %d.\n", tankID);
    }
}

void processRefillRequest()
{
    int tankID, i;

    if (pqCount == 0)
    {
        printf("No refill requests available.\n");
        return;
    }

    tankID = pqTank[0];

    printf("Request of Tank ID %d (Zone %c) processed successfully.\n",
           tankID, pqZone[0]);

    addSupplyLog(tankID);

    for (i = 0; i < pqCount - 1; i++)
    {
        pqTank[i] = pqTank[i + 1];
        pqZone[i] = pqZone[i + 1];
        pqPriority[i] = pqPriority[i + 1];
    }

    pqCount--;
}

void displayRefillRequests()
{
    int i;

    if (pqCount == 0)
    {
        printf("No refill requests available.\n");
        return;
    }

    printf("\n----- Tank Refill Requests -----\n");

    for (i = 0; i < pqCount; i++)
    {
        printf("Zone: %c | Tank ID: %d | Priority: %s\n",
               pqZone[i], pqTank[i], priorityName[pqPriority[i]]);
    }
}