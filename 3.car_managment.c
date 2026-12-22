#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Car {
    char model[30], company[30];
    float price;
    int engine;
    struct Car *prev, *next;
};

struct Car *head = NULL;

// Function declarations
void insert();
void deleteCar();
void update();
void range();
void search();
void display();
struct Car *find();

int main() {
    int ch;

    while (1) {
        printf("\n1.Insert 2.Delete 3.Update");
        printf("\n4.Range 5.Search 6.Display 0.Exit");
        printf("\nEnter choice: ");
        if (scanf("%d", &ch) != 1) break;

        switch (ch) {
            case 1: insert(); break;
            case 2: deleteCar(); break;
            case 3: update(); break;
            case 4: range(); break;
            case 5: search(); break;
            case 6: display(); break;
            case 0: return 0;
            default: printf("Invalid choice\n");
        }
    }
    return 0;
}

// 1. Insert Car
void insert() {
    struct Car *p = malloc(sizeof(struct Car));
    if (p == NULL) return;

    printf("Enter model, company, price and CC: ");
    if (scanf("%29s %29s %f %d", p->model, p->company,
              &p->price, &p->engine) != 4) {
        free(p);
        return;
    }

    p->prev = NULL;
    p->next = head;

    if (head != NULL)
        head->prev = p;

    head = p;
    printf("Car inserted\n");
}

// Common function to find a car
struct Car *find() {
    char name[30];
    struct Car *p = head;

    printf("Enter model: ");
    if (scanf("%29s", name) != 1) return NULL;

    while (p != NULL) {
        if (strcmp(p->model, name) == 0)
            return p;

        p = p->next;
    }

    printf("Car not found\n");
    return NULL;
}

// 2. Delete Car
void deleteCar() {
    struct Car *p = find();

    if (p == NULL) return;

    if (p->prev != NULL)
        p->prev->next = p->next;
    else
        head = p->next;

    if (p->next != NULL)
        p->next->prev = p->prev;

    free(p);
    printf("Car deleted\n");
}

// 3. Update Price
void update() {
    struct Car *p = find();

    if (p != NULL) {
        printf("Enter new price: ");
        if (scanf("%f", &p->price) == 1)
            printf("Price updated\n");
    }
}

// 4. Price Range
void range() {
    float min, max;
    struct Car *p = head;

    printf("Enter minimum and maximum price: ");
    if (scanf("%f%f", &min, &max) != 2) return;

    while (p != NULL) {
        if (p->price >= min && p->price <= max)
            printf("%s %.2f\n", p->model, p->price);

        p = p->next;
    }
}

// 5. Search Car
void search() {
    struct Car *p = find();

    if (p != NULL)
        printf("%s %s %.2f %d\n", p->model,
               p->company, p->price, p->engine);
}

// 6. Display All Cars
void display() {
    struct Car *p = head;

    while (p != NULL) {
        printf("%s %s %.2f %d\n", p->model,
               p->company, p->price, p->engine);

        p = p->next;
    }
}