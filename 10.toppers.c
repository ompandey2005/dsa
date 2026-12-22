#include <stdio.h>

struct Student {
    int roll;
    char name[30];
    float percent;
};

int main() {
    struct Student s[100], temp;
    int n;

    printf("Enter number of students (max 100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        printf("Invalid number\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter roll, name, percentage: ");
        scanf("%d %29s %f", &s[i].roll, s[i].name, &s[i].percent);
    }
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (s[j].percent < s[j + 1].percent) {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }

    printf("\nTop toppers:\n");
    for (int i = 0; i < n && i < 10; i++)
        printf("%d. %d %s %.2f%%\n", i + 1, s[i].roll, s[i].name, s[i].percent);
    return 0;
}