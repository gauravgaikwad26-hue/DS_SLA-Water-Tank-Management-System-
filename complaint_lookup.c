#include <stdio.h>
#include <string.h>

#define MAX_COMPLAINTS 10

/* Complaint records are kept in an array sorted by Complaint ID,
   so that Binary Search can be used to find a complaint */
struct Complaint
{
    int complaintID;
    int tankID;
    char description[100];
};

struct Complaint complaints[MAX_COMPLAINTS];
int complaintCount = 0;

/* readNumber() is defined in tank_refill_requests.c */
int readNumber();

/* Binary Search on the sorted array.
   Returns the index of the complaint, or -1 if it is not found. */
int binarySearchComplaint(int complaintID)
{
    int low = 0;
    int high = complaintCount - 1;
    int mid;

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (complaints[mid].complaintID == complaintID)
            return mid;

        if (complaintID < complaints[mid].complaintID)
            high = mid - 1;

        else
            low = mid + 1;
    }

    return -1;
}

/* Add a complaint at its correct position so that the array stays sorted */
void addComplaint()
{
    int complaintID, tankID;
    int i, ch;
    char description[100];

    if (complaintCount == MAX_COMPLAINTS)
    {
        printf("Complaint list is full.\n");
        return;
    }

    printf("Enter Complaint ID: ");
    complaintID = readNumber();

    if (complaintID <= 0)
    {
        printf("Invalid Complaint ID. Please enter a positive ID.\n");
        return;
    }

    if (binarySearchComplaint(complaintID) != -1)
    {
        printf("Complaint ID already exists.\n");
        return;
    }

    printf("Enter Tank ID: ");
    tankID = readNumber();

    if (tankID <= 0)
    {
        printf("Invalid Tank ID. Please enter a positive ID.\n");
        return;
    }

    printf("Enter Complaint Description: ");

    if (fgets(description, sizeof(description), stdin) == NULL)
        return;

    /* If the line was longer than the array, remove the extra characters */
    if (strchr(description, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
    }

    description[strcspn(description, "\n")] = '\0';

    if (strlen(description) == 0)
    {
        printf("Complaint description cannot be empty.\n");
        return;
    }

    /* Shift larger complaint IDs one place to the right */
    i = complaintCount - 1;

    while (i >= 0 && complaints[i].complaintID > complaintID)
    {
        complaints[i + 1] = complaints[i];
        i--;
    }

    complaints[i + 1].complaintID = complaintID;
    complaints[i + 1].tankID = tankID;
    strcpy(complaints[i + 1].description, description);

    complaintCount++;

    printf("Complaint ID %d added successfully.\n", complaintID);
}

/* Search a complaint by its ID using Binary Search */
void searchComplaint()
{
    int complaintID, index;

    if (complaintCount == 0)
    {
        printf("No complaints available.\n");
        return;
    }

    printf("Enter Complaint ID to search: ");
    complaintID = readNumber();

    if (complaintID <= 0)
    {
        printf("Invalid Complaint ID. Please enter a positive ID.\n");
        return;
    }

    index = binarySearchComplaint(complaintID);

    if (index == -1)
    {
        printf("Complaint ID %d not found.\n", complaintID);
        return;
    }

    printf("\n----- Complaint Found -----\n");
    printf("Complaint ID: %d\n", complaints[index].complaintID);
    printf("Tank ID: %d\n", complaints[index].tankID);
    printf("Description: %s\n", complaints[index].description);
}

/* Display all complaints in order of Complaint ID */
void displayComplaints()
{
    int i;

    if (complaintCount == 0)
    {
        printf("No complaints available.\n");
        return;
    }

    printf("\n----- Complaints -----\n");

    for (i = 0; i < complaintCount; i++)
    {
        printf("Complaint ID: %d | Tank ID: %d | %s\n",
               complaints[i].complaintID,
               complaints[i].tankID,
               complaints[i].description);
    }
}
