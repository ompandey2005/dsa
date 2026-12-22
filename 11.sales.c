#include <stdio.h>

struct Sale {
    int id;
    char customer[20], product[20];
    int quantity;
    float total;
};

// join two sorted halves
void merge(struct Sale s[], int low, int mid, int high) {
    struct Sale temp[100];
    int i = low, j = mid + 1, k = 0;

    while (i <= mid && j <= high)
        temp[k++] = (s[i].total >= s[j].total) ? s[i++] : s[j++];
    while (i <= mid)  temp[k++] = s[i++];
    while (j <= high) temp[k++] = s[j++];

    for (i = 0; i < k; i++)
        s[low + i] = temp[i];
}

void mergeSort(struct Sale s[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(s, low, mid);          
        mergeSort(s, mid + 1, high);    
        merge(s, low, mid, high);
    }
}

void display(struct Sale s[], int n) {
    printf("%-6s%-12s%-12s%-5s%s\n", "ID", "Customer", "Product", "Qty", "Total");
    for (int i = 0; i < n; i++)
        printf("%-6d%-12s%-12s%-5d%.2f\n", s[i].id, s[i].customer,
               s[i].product, s[i].quantity, s[i].total);
}

int main() {
    struct Sale s[] = {
        {101, "Amit",  "Mouse",    2,  900},
        {102, "Neha",  "Laptop",   1,  45000},
        {103, "Ravi",  "Keyboard", 3,  2400},
        {104, "Sneha", "Monitor",  2,  18000},
        {105, "Vikas", "Printer",  1,  7500}
    };
    int n = sizeof(s) / sizeof(s[0]);

    printf("Before sorting:\n");
    display(s, n);

    mergeSort(s, 0, n - 1);

    printf("\nAfter sorting:\n");
    display(s, n);
    return 0;
}