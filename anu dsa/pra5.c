
#include <stdio.h>

#define SIZE 5

// Structure for customer ticket
struct Ticket
{
    int id;
    char name[50];
    char problem[100];
};

// Circular Queue
struct Ticket queue[SIZE];

int front = -1;
int rear = -1;

// Function to submit a ticket
void submitTicket()
{
    if ((rear + 1) % SIZE == front)
    {
        printf("\nTicket Queue is Full!\n");
        return;
    }

    if (front == -1)
    {
        front = 0;
    }

    rear = (rear + 1) % SIZE;

    printf("\nEnter Ticket ID: ");
    scanf("%d", &queue[rear].id);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", queue[rear].name);

    printf("Enter Problem: ");
    scanf(" %[^\n]", queue[rear].problem);

    printf("\nTicket Submitted Successfully!\n");
}

// Function to process a ticket
void processTicket()
{
    if (front == -1)
    {
        printf("\nNo Tickets to Process!\n");
        return;
    }

    printf("\nProcessing Ticket...");
    printf("\nTicket ID: %d", queue[front].id);
    printf("\nCustomer Name: %s", queue[front].name);
    printf("\nProblem: %s\n", queue[front].problem);

    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % SIZE;
    }

    printf("\nTicket Processed Successfully!\n");
}

// Function to display pending tickets
void displayTickets()
{
    int i;

    if (front == -1)
    {
        printf("\nNo Pending Tickets!\n");
        return;
    }

    printf("\n----- PENDING TICKETS -----\n");

    i = front;

    while (1)
    {
        printf("\nTicket ID: %d", queue[i].id);
        printf("\nCustomer Name: %s", queue[i].name);
        printf("\nProblem: %s\n", queue[i].problem);

        if (i == rear)
        {
            break;
        }

        i = (i + 1) % SIZE;
    }
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== CUSTOMER SUPPORT SYSTEM =====");
        printf("\n1. Submit Ticket");
        printf("\n2. Process Ticket");
        printf("\n3. Display Tickets");
        printf("\n4. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                submitTicket();
                break;

            case 2:
                processTicket();
                break;

            case 3:
                displayTickets();
                break;

            case 4:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
