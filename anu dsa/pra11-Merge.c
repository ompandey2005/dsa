// by using merge sort algorithm to sort sales data in descending order based on the amount of sale.

#include <stdio.h>

struct Sale
{
    int salesID;
    char customer[50];
    char product[50];
    int quantity;
    float amount;
};

struct Sale s[100], temp[100];

void merge(int low, int mid, int high)
{
    int i = low, j = mid + 1, k = low;

    while (i <= mid && j <= high)
    {
        // Descending order
        if (s[i].amount >= s[j].amount)
            temp[k++] = s[i++];
        else
            temp[k++] = s[j++];
    }

    while (i <= mid)
        temp[k++] = s[i++];

    while (j <= high)
        temp[k++] = s[j++];

    for (i = low; i <= high; i++)
        s[i] = temp[i];
}

void mergeSort(int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

        mergeSort(low, mid);
        mergeSort(mid + 1, high);
        merge(low, mid, high);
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

    // Sort using Merge Sort
    mergeSort(0, n - 1);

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
