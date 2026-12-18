
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for car
struct Car
{
    char model[50];
    char company[50];
    float price;
    int engine;
    struct Car *prev;
    struct Car *next;
};

// Starting point
struct Car *head = NULL;

// Function to insert a new car
void insertCar()
{
    struct Car *newCar;

    newCar = (struct Car*)malloc(sizeof(struct Car));

    printf("\nEnter Car Model: ");
    scanf(" %[^\n]", newCar->model);

    printf("Enter Company Name: ");
    scanf(" %[^\n]", newCar->company);

    printf("Enter Car Price: ");
    scanf("%f", &newCar->price);

    printf("Enter Engine Capacity (CC): ");
    scanf("%d", &newCar->engine);

    newCar->prev = NULL;
    newCar->next = head;

    if (head != NULL)
    {
        head->prev = newCar;
    }

    head = newCar;

    printf("\nCar added successfully!\n");
}

// Function to delete a car
void deleteCar()
{
    char model[50];
    struct Car *temp = head;

    printf("\nEnter Car Model to Delete: ");
    scanf(" %[^\n]", model);

    while (temp != NULL)
    {
        if (strcmp(temp->model, model) == 0)
        {
            if (temp->prev != NULL)
                temp->prev->next = temp->next;
            else
                head = temp->next;

            if (temp->next != NULL)
                temp->next->prev = temp->prev;

            free(temp);

            printf("\nCar deleted successfully!\n");
            return;
        }

        temp = temp->next;
    }

    printf("\nCar not found!\n");
}

// Function to update car price
void updatePrice()
{
    char model[50];
    struct Car *temp = head;

    printf("\nEnter Car Model: ");
    scanf(" %[^\n]", model);

    while (temp != NULL)
    {
        if (strcmp(temp->model, model) == 0)
        {
            printf("Enter New Price: ");
            scanf("%f", &temp->price);

            printf("\nPrice updated successfully!\n");
            return;
        }

        temp = temp->next;
    }

    printf("\nCar not found!\n");
}

// Function to display all cars
void displayCars()
{
    struct Car *temp = head;

    if (head == NULL)
    {
        printf("\nNo cars available!\n");
        return;
    }

    printf("\n----- CAR LIST -----\n");

    while (temp != NULL)
    {
        printf("\nModel: %s", temp->model);
        printf("\nCompany: %s", temp->company);
        printf("\nPrice: %.2f", temp->price);
        printf("\nEngine: %d CC\n", temp->engine);

        temp = temp->next;
    }
}

// Function to search for a car
void searchCar()
{
    char model[50];
    struct Car *temp = head;

    printf("\nEnter Car Model to Search: ");
    scanf(" %[^\n]", model);

    while (temp != NULL)
    {
        if (strcmp(temp->model, model) == 0)
        {
            printf("\nCar Found!");
            printf("\nModel: %s", temp->model);
            printf("\nCompany: %s", temp->company);
            printf("\nPrice: %.2f", temp->price);
            printf("\nEngine: %d CC\n", temp->engine);
            return;
        }

        temp = temp->next;
    }

    printf("\nCar not found!\n");
}

// Function to display cars in price range
void priceRange()
{
    float min, max;
    int found = 0;

    struct Car *temp = head;

    printf("\nEnter Minimum Price: ");
    scanf("%f", &min);

    printf("Enter Maximum Price: ");
    scanf("%f", &max);

    if (min > max)
    {
        printf("\nInvalid price range!\n");
        return;
    }

    printf("\nCars within this price range:\n");

    while (temp != NULL)
    {
        if (temp->price >= min && temp->price <= max)
        {
            printf("\nModel: %s", temp->model);
            printf("\nCompany: %s", temp->company);
            printf("\nPrice: %.2f", temp->price);
            printf("\nEngine: %d CC\n", temp->engine);

            found = 1;
        }

        temp = temp->next;
    }

    if (found == 0)
    {
        printf("\nNo cars found in this price range!\n");
    }
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== CAR MANAGEMENT SYSTEM =====");
        printf("\n1. Insert New Car");
        printf("\n2. Delete Car");
        printf("\n3. Update Car Price");
        printf("\n4. Display All Cars");
        printf("\n5. Search Car");
        printf("\n6. Display Cars by Price Range");
        printf("\n7. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insertCar();
                break;

            case 2:
                deleteCar();
                break;

            case 3:
                updatePrice();
                break;

            case 4:
                displayCars();
                break;

            case 5:
                searchCar();
                break;

            case 6:
                priceRange();
                break;

            case 7:
                printf("\nThank You!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
