#include <stdio.h>

#define SIZE 5

int supplyLogs[SIZE];
int front = -1;
int rear = -1;
int logCount = 0;

void addSupplyLog(int tankId)
{
    if (logCount == SIZE)
    {
        front = (front + 1) % SIZE;
    }
    else
    {
        logCount++;

        if (front == -1)
            front = 0;
    }

    rear = (rear + 1) % SIZE;

    supplyLogs[rear] = tankId;

    printf("Logs Updated.\n");
}

void displaySupplyLogs()
{
    int i, index;

    if (logCount == 0)
    {
        printf("No supply logs available.\n");
        return;
    }

    printf("\n----- Supply Logs -----\n");

    index = front;

    for (i = 0; i < logCount; i++)
    {
        printf("Tank ID: %d\n", supplyLogs[index]);

        index = (index + 1) % SIZE;
    }
}