#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Alert
{
    int tankID;
    char message[100];

    struct Alert *next;
};

struct Alert *head = NULL;

void addAlertLog(int tankID, const char message[])
{
    struct Alert *newNode;
    struct Alert *temp;

    newNode = (struct Alert *)malloc(sizeof(struct Alert));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->tankID = tankID;

    strcpy(newNode->message, message);

    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }
}

void addOtherAlert()
{
    int tankID;
    char message[100];

    printf("Enter Tank ID: ");

    if (scanf("%d", &tankID) != 1)
    {
        printf("Invalid Tank ID.\n");

        while (getchar() != '\n');
        return;
    }

    while (getchar() != '\n');

    if (tankID <= 0)
    {
        printf("Invalid Tank ID. Please enter a positive ID.\n");
        return;
    }

    printf("Enter Alert Message: ");

    if (fgets(message, sizeof(message), stdin) == NULL)
        return;

    message[strcspn(message, "\n")] = '\0';

    if (strlen(message) == 0)
    {
        printf("Alert message cannot be empty.\n");
        return;
    }

    addAlertLog(tankID, message);

    printf("Alert added successfully.\n");
}

void displayAlertLogs()
{
    struct Alert *temp;

    if (head == NULL)
    {
        printf("No alert logs available.\n");
        return;
    }

    printf("\n----- Alert Logs -----\n");

    temp = head;

    while (temp != NULL)
    {
        printf("Tank ID: %d | Alert: %s\n",
               temp->tankID, temp->message);

        temp = temp->next;
    }
}