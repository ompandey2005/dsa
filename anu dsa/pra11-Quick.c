// by using quick sort algorithm to sort sales data in descending order based on the amount of sale.
#include <stdio.h>

struct Sale
{
    int salesID;
    char customer[50];
    char product[50];
    int quantity;
    float amount;
};

struct Sale s[100];

void swap(struct Sale *a, struct Sale *b)
{
    struct Sale temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int low, int high)
{
    float pivot = s[high].amount;
    int i = low - 1;
    int j;

    // Arrange records in descending order
    for (j = low; j < high; j++)
    {
        if (s[j].amount >= pivot)
        {
            i++;
            swap(&s[i], &s[j]);
        }
    }

    swap(&s[i + 1], &s[high]);

    return i + 1;
}

void quickSort(int low, int high)
{
    if (low < high)
    {
        int pi = partition(low, high);

        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

int main()
{
    int n, i;

    printf("Enter number of sales records: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid number of records!\n");
        return 0;
    }

    // Accept sales details
    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of sale %d\n", i + 1);

        printf("Sales ID: ");
        scanf("%d", &s[i].salesID);

        printf("Customer Name: ");
        scanf("%49s", s[i].customer);

        printf("Product Name: ");
        scanf("%49s", s[i].product);

        printf("Quantity Sold: ");
        scanf("%d", &s[i].quantity);

        printf("Total Sale Amount: ");
        scanf("%f", &s[i].amount);
    }

    // Sort using Quick Sort
    quickSort(0, n - 1);

    // Display sorted sales records
    printf("\n===== SALES DATA IN DESCENDING ORDER =====\n");
    printf("ID\tCustomer\tProduct\tQuantity\tAmount\n");

    for (i = 0; i < n; i++)
    {
        printf("%d\t%s\t\t%s\t%d\t\t%.2f\n",
               s[i].salesID,
               s[i].customer,
               s[i].product,
               s[i].quantity,
               s[i].amount);
    }

    return 0;
}
