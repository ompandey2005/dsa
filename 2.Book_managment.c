
#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char name[50];
    struct Book *next;
};

struct Book *head = NULL;

// Add Book
void addBook() {
    struct Book *newBook;

    newBook = (struct Book*)malloc(sizeof(struct Book));

    printf("Enter Book ID: ");
    scanf("%d", &newBook->id);

    printf("Enter Book Name: ");
    scanf("%49s", newBook->name);

    newBook->next = head;
    head = newBook;

    printf("Book added successfully!\n");
}

// Display Books
void displayBooks() {
    struct Book *temp = head;

    if (head == NULL) {
        printf("No books available!\n");
        return;
    }

    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s\n", temp->name);
        temp = temp->next;
    }
}

// Search Book
void searchBook() {
    int id;
    struct Book *temp = head;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Book Found: %s\n", temp->name);
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Delete Book
void deleteBook() {
    int id;
    struct Book *temp = head, *prev = NULL;

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Book not found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Book deleted successfully!\n");
}

// Count Books
void countBooks() {
    int count = 0;
    struct Book *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("Total Books: %d\n", count);
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n--- BOOK MANAGEMENT SYSTEM ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Count Books\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                deleteBook();
                break;

            case 5:
                countBooks();
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
