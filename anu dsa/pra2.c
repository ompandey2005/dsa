#include <stdio.h>
#include <stdlib.h>

// Structure for a book
struct Book
{
    int id;
    char name[50];
    struct Book *next;
};

// Starting point of linked list
struct Book *head = NULL;

// Function to add a book
void addBook()
{
    struct Book *newBook;

    newBook = (struct Book*)malloc(sizeof(struct Book));

    printf("\nEnter Book ID: ");
    scanf("%d", &newBook->id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", newBook->name);

    newBook->next = head;
    head = newBook;

    printf("\nBook added successfully!\n");
}

// Function to remove a book
void removeBook()
{
    int id;
    struct Book *temp = head;
    struct Book *prev = NULL;

    printf("\nEnter Book ID to remove: ");
    scanf("%d", &id);

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            printf("\nBook removed successfully!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nBook not found!\n");
}

// Function to display all books
void displayBooks()
{
    struct Book *temp = head;

    if (head == NULL)
    {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n--- Book List ---\n");

    while (temp != NULL)
    {
        printf("\nBook ID: %d", temp->id);
        printf("\nBook Name: %s\n", temp->name);

        temp = temp->next;
    }
}

// Function to search for a book
void searchBook()
{
    int id;
    struct Book *temp = head;

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            printf("\nBook Found!");
            printf("\nBook ID: %d", temp->id);
            printf("\nBook Name: %s\n", temp->name);
            return;
        }

        temp = temp->next;
    }

    printf("\nBook not found!\n");
}

// Function to count total books
void countBooks()
{
    int count = 0;
    struct Book *temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    printf("\nTotal Books: %d\n", count);
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== BOOK MANAGEMENT SYSTEM =====");
        printf("\n1. Add Book");
        printf("\n2. Remove Book");
        printf("\n3. Display Books");
        printf("\n4. Search Book");
        printf("\n5. Count Books");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                removeBook();
                break;

            case 3:
                displayBooks();
                break;

            case 4:
                searchBook();
                break;

            case 5:
                countBooks();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
