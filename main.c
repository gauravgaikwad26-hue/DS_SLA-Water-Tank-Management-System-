
#include <stdio.h>
#include <stdlib.h>

void addRefillRequest();
void processRefillRequest();
void displayRefillRequests();

void displaySupplyLogs();

void addOtherAlert();
void displayAlertLogs();

void showZoneWiseTanks();
void findZone();
void deleteTank();

void addComplaint();
void searchComplaint();
void displayComplaints();

#define INPUT_ERROR -9998
#define END_INPUT   -9999

int getChoice()
{
    char input[50];
    char *end;
    long choice;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return END_INPUT;

    choice = strtol(input, &end, 10);

    if (end == input || (*end != '\n' && *end != '\0'))
    {
        printf("Invalid input. Please enter a number.\n");
        return INPUT_ERROR;
    }

    return (int)choice;
}

void refillMenu()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|          TANK REFILL REQUESTS        |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Add Refill Request               |\n");
        printf("|  2. Process Refill Request           |\n");
        printf("|  3. Display Refill Requests          |\n");
        printf("|  4. Back                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                addRefillRequest();
                break;

            case 2:
                processRefillRequest();
                break;

            case 3:
                displayRefillRequests();
                break;

            case 4:
                break;

            case INPUT_ERROR:
            case END_INPUT:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4 && choice != END_INPUT);
}

void supplyMenu()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|               SUPPLY LOGS            |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Display Supply Logs              |\n");
        printf("|  2. Back                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                displaySupplyLogs();
                break;

            case 2:
                break;

            case INPUT_ERROR:
            case END_INPUT:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 2 && choice != END_INPUT);
}

void alertMenu()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|                ALERT LOGS            |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Add Other Alert                  |\n");
        printf("|  2. Display Alert Logs               |\n");
        printf("|  3. Back                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                addOtherAlert();
                break;

            case 2:
                displayAlertLogs();
                break;

            case 3:
                break;

            case INPUT_ERROR:
            case END_INPUT:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 3 && choice != END_INPUT);
}

void zoneMenu()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|             ZONE-WISE TANKS          |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Display Tanks by Zone            |\n");
        printf("|  2. Search a Zone                    |\n");
        printf("|  3. Delete a Tank                    |\n");
        printf("|  4. Back                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                showZoneWiseTanks();
                break;

            case 2:
                findZone();
                break;

            case 3:
                deleteTank();
                break;

            case 4:
                break;

            case INPUT_ERROR:
            case END_INPUT:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4 && choice != END_INPUT);
}

void complaintMenu()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|            COMPLAINT LOOKUP          |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Add Complaint                    |\n");
        printf("|  2. Search Complaint by ID           |\n");
        printf("|  3. Display All Complaints           |\n");
        printf("|  4. Back                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                addComplaint();
                break;

            case 2:
                searchComplaint();
                break;

            case 3:
                displayComplaints();
                break;

            case 4:
                break;

            case INPUT_ERROR:
            case END_INPUT:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4 && choice != END_INPUT);
}

int main()
{
    int choice;

    do
    {
        printf("\n+--------------------------------------+\n");
        printf("|       WATER TANK MANAGEMENT SYSTEM   |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Tank Refill Requests             |\n");
        printf("|  2. Supply Logs                      |\n");
        printf("|  3. Alert Logs                       |\n");
        printf("|  4. Zone-Wise Tanks                  |\n");
        printf("|  5. Complaint Lookup                 |\n");
        printf("|  6. Exit                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");
        choice = getChoice();

        switch (choice)
        {
            case 1:
                refillMenu();
                break;

            case 2:
                supplyMenu();
                break;

            case 3:
                alertMenu();
                break;

            case 4:
                zoneMenu();
                break;

            case 5:
                complaintMenu();
                break;

            case 6:
                printf("Exiting Water Tank Management System.\n");
                break;

            case INPUT_ERROR:
                break;

            case END_INPUT:
                printf("\nInput ended. Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 6 && choice != END_INPUT);

    return 0;
}
