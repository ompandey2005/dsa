
#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float percentage;
};

int main()
{
    struct Student s[100], temp;
    int n, i, j, top;

    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid number of students!\n");
        return 0;
    }

    // Accept student details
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

    // Bubble Sort in descending order
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (s[j].percentage < s[j + 1].percentage)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    // Find first 10 toppers
    top = (n < 10) ? n : 10;

    printf("\n========== TOP 10 STUDENTS ==========\n");

    printf("Rank\tRoll No\tName\tPercentage\n");

    for (i = 0; i < top; i++)
    {
        printf("%d\t%d\t%s\t%.2f%%\n",
               i + 1,
               s[i].roll,
               s[i].name,
               s[i].percentage);
    }

    return 0;
}
