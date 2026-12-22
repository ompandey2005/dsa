// Pawan Bhagwan Patil | Roll No. 47 | Div A
// Customer Support Ticket System using Circular Queue
#include <stdio.h>
#define SIZE 5

struct Ticket {
    int id;
    char issue[50];
};

struct Ticket queue[SIZE];
int front = 0, count = 0, nextId = 1;

// Add a ticket at the rear
void submit() {
    if (count == SIZE) {
        printf("Queue is full!\n");
        return;
    }
    int rear = (front + count) % SIZE;     // wraps around to 0
    queue[rear].id = nextId++;
    printf("Enter issue: ");
    scanf(" %49[^\n]", queue[rear].issue);
    printf("Ticket %d submitted\n", queue[rear].id);
    count++;
}

// Remove the ticket at the front
void process() {
    if (count == 0) {
        printf("No tickets to process\n");
        return;
    }
    printf("Processed ticket %d: %s\n", queue[front].id, queue[front].issue);
    front = (front + 1) % SIZE;
    count--;
}

// Show all waiting tickets
void display() {
    printf("Waiting tickets: %d of %d\n", count, SIZE);
    for (int i = 0; i < count; i++) {
        int pos = (front + i) % SIZE;
        printf("  Ticket %d: %s\n", queue[pos].id, queue[pos].issue);
    }
}

int main() {
    int choice;
    do {
        printf("\n1.Submit  2.Process  3.Status  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) submit();
        else if (choice == 2) process();
        else if (choice == 3) display();
        else if (choice != 4) printf("Invalid choice\n");
    } while (choice != 4);
    return 0;
}