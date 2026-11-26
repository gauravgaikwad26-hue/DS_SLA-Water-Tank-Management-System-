
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Node
{
    int tankID;
    char zoneID;
    struct Node *left;
    struct Node *right;
};

struct Node *root = NULL;

/* Function to compare Zone ID and Tank ID */
int compareValues(char z1, int t1, char z2, int t2)
{
    if (z1 < z2)
        return -1;

    if (z1 > z2)
        return 1;

    if (t1 < t2)
        return -1;

    if (t1 > t2)
        return 1;

    return 0;
}

/* Create a new BST node */
struct Node* createNode(int tankID, char zoneID)
{
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    newNode->tankID = tankID;
    newNode->zoneID = zoneID;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

/* Insert a tank into BST */
struct Node* insertTank(struct Node *temp, int tankID,
                        char zoneID, int *inserted)
{
    int result;

    if (temp == NULL)
    {
        temp = createNode(tankID, zoneID);

        if (temp != NULL)
            *inserted = 1;

        return temp;
    }

    result = compareValues(zoneID, tankID,
                           temp->zoneID, temp->tankID);

    if (result < 0)
        temp->left = insertTank(temp->left, tankID, zoneID, inserted);

    else if (result > 0)
        temp->right = insertTank(temp->right, tankID, zoneID, inserted);

    /* result == 0: tank already exists, nothing to insert */

    return temp;
}

/* Check whether a tank already exists in the BST */
int tankExists(char zoneID, int tankID)
{
    struct Node *temp = root;
    int result;

    while (temp != NULL)
    {
        result = compareValues(zoneID, tankID,
                               temp->zoneID, temp->tankID);

        if (result == 0)
            return 1;

        temp = (result < 0) ? temp->left : temp->right;
    }

    return 0;
}

/* Read a Zone ID (single letter A-Z) from the keyboard.
   Returns the upper-case letter, or 0 if the input is invalid. */
char readZone()
{
    char input[50];
    int i = 0;
    char zone;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    while (input[i] == ' ' || input[i] == '\t')
        i++;

    if (!isalpha((unsigned char)input[i]))
        return 0;

    zone = (char)toupper((unsigned char)input[i]);
    i++;

    while (input[i] == ' ' || input[i] == '\t')
        i++;

    if (input[i] != '\n' && input[i] != '\0')
        return 0;

    return zone;
}

/* Called by the refill module: make sure the tank is recorded in its zone.
   Returns 1 if newly registered, 0 if it was already registered,
   -1 if memory allocation failed. */
int registerTank(int tankID, char zoneID)
{
    int inserted = 0;

    if (tankExists(zoneID, tankID))
        return 0;

    root = insertTank(root, tankID, zoneID, &inserted);

    return inserted ? 1 : -1;
}

/* Display all tanks using inorder traversal */
void inorder(struct Node *temp)
{
    if (temp == NULL)
        return;

    inorder(temp->left);

    printf("Zone ID: %c | Tank ID: %d\n",
           temp->zoneID, temp->tankID);

    inorder(temp->right);
}

void showZoneWiseTanks()
{
    if (root == NULL)
    {
        printf("No tank records available.\n");
        return;
    }

    printf("\n----- Tanks by Zone -----\n");
    inorder(root);
}

/* Display tanks belonging to a particular zone */
void displayZoneTanks(struct Node *temp, char zoneID)
{
    if (temp == NULL)
        return;

    displayZoneTanks(temp->left, zoneID);

    if (temp->zoneID == zoneID)
        printf("Tank ID: %d\n", temp->tankID);

    displayZoneTanks(temp->right, zoneID);
}

/* Search for a zone */
int searchZone(struct Node *temp, char zoneID)
{
    if (temp == NULL)
        return 0;

    if (zoneID == temp->zoneID)
        return 1;

    if (zoneID < temp->zoneID)
        return searchZone(temp->left, zoneID);

    return searchZone(temp->right, zoneID);
}

void findZone()
{
    char zoneID;

    printf("Enter Zone ID to search: ");
    zoneID = readZone();

    if (zoneID == 0)
    {
        printf("Invalid Zone ID. Please enter a letter from A to Z.\n");
        return;
    }

    if (!searchZone(root, zoneID))
    {
        printf("Zone %c not found.\n", zoneID);
        return;
    }

    printf("\nTanks in Zone %c:\n", zoneID);
    displayZoneTanks(root, zoneID);
}

/* Find the smallest node in a subtree */
struct Node* findMin(struct Node *temp)
{
    while (temp->left != NULL)
        temp = temp->left;

    return temp;
}

/* Delete a tank from BST */
struct Node* deleteTankNode(struct Node *temp,
                            char zoneID, int tankID,
                            int *deleted)
{
    int result;
    struct Node *successor, *child;

    if (temp == NULL)
        return NULL;

    result = compareValues(zoneID, tankID,
                           temp->zoneID, temp->tankID);

    if (result < 0)
        temp->left = deleteTankNode(temp->left, zoneID, tankID, deleted);

    else if (result > 0)
        temp->right = deleteTankNode(temp->right, zoneID, tankID, deleted);

    else
    {
        *deleted = 1;

        /* No child or one child */
        if (temp->left == NULL || temp->right == NULL)
        {
            child = (temp->left != NULL) ? temp->left : temp->right;
            free(temp);
            return child;
        }

        /* Two children */
        successor = findMin(temp->right);

        temp->tankID = successor->tankID;
        temp->zoneID = successor->zoneID;

        temp->right = deleteTankNode(temp->right,
                                     successor->zoneID,
                                     successor->tankID,
                                     deleted);
    }

    return temp;
}

/* readNumber() is defined in tank_refill_requests.c */
int readNumber();

/* Delete a tank */
void deleteTank()
{
    int tankID, deleted = 0;
    char zoneID;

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

    root = deleteTankNode(root, zoneID, tankID, &deleted);

    if (deleted)
        printf("Tank deleted successfully.\n");
    else
        printf("Tank ID not found in the specified zone.\n");
}
