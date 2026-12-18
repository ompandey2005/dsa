
#include <stdio.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    float percentage;
};

int main()
{
    struct Student s[100], temp;
    int n, i, j, key;
    int low, high, mid;
    int linearFound = -1, binaryFound = -1;
    int linearCount = 0, binaryCount = 0;

    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid number of students!\n");
        return 0;
    }

    // Enter student details
    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Roll Number: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf("%49s", s[i].name);

        printf("Percentage: ");
        scanf("%f", &s[i].percentage);
    }

    // Display student database
    printf("\nStudent Database:\n");
    printf("Roll No\tName\tPercentage\n");

    for (i = 0; i < n; i++)
    {
        printf("%d\t%s\t%.2f\n",
               s[i].roll, s[i].name, s[i].percentage);
    }

    printf("\nEnter roll number to search: ");
    scanf("%d", &key);

    // LINEAR SEARCH
    for (i = 0; i < n; i++)
    {
        linearCount++;

        if (s[i].roll == key)
        {
            linearFound = i;
            break;
        }
    }

    // Sort students by roll number for binary search
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (s[j].roll > s[j + 1].roll)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    // BINARY SEARCH
    low = 0;
    high = n - 1;

    while (low <= high)
    {
        mid = (low + high) / 2;
        binaryCount++;

        if (s[mid].roll == key)
        {
            binaryFound = mid;
            break;
        }
        else if (s[mid].roll < key)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    // Display Linear Search result
    printf("\n--- Linear Search Result ---\n");

    if (linearFound != -1)
    {
        printf("Student Found!\n");
        printf("Roll Number: %d\n", key);
        printf("Name: %s\n", s[0].name);

        // Find the matching name from original database
        for (i = 0; i < n; i++)
        {
            if (s[i].roll == key)
            {
                printf("Name: %s\n", s[i].name);
                printf("Percentage: %.2f\n", s[i].percentage);
                break;
            }
        }
    }
    else
    {
        printf("Student Not Found!\n");
    }

    // Display Binary Search result
    printf("\n--- Binary Search Result ---\n");

    if (binaryFound != -1)
    {
        printf("Student Found!\n");
        printf("Roll Number: %d\n", s[binaryFound].roll);
        printf("Name: %s\n", s[binaryFound].name);
        printf("Percentage: %.2f\n", s[binaryFound].percentage);
    }
    else
    {
        printf("Student Not Found!\n");
    }

    // Compare performance
    printf("\n--- Performance Comparison ---\n");
    printf("Linear Search Comparisons: %d\n", linearCount);
    printf("Binary Search Comparisons: %d\n", binaryCount);

    return 0;
}
