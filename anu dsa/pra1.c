#include <stdio.h>

int main(void)
{
    int rows = 3;
    int columns = 4;

    /* Each entry stores {row, column, value}. */
    int sparse[][3] = {
        {0, 1, 5},
        {1, 3, 8},
        {2, 0, 3}
    };

    /* Find how many entries are in the array. */
    int nonZero = sizeof(sparse) / sizeof(sparse[0]);

    /* Reserve one output entry for each input entry. */
    int transpose[sizeof(sparse) / sizeof(sparse[0])][3];

    for (int i = 0; i < nonZero; i++) {
        transpose[i][0] = sparse[i][1];  /* New row = old column */
        transpose[i][1] = sparse[i][0];  /* New column = old row */
        transpose[i][2] = sparse[i][2];  /* Copy the value */
    }

    printf("Original matrix (%d x %d)\n", rows, columns);
    printf("Row\tColumn\tValue\n");

    for (int i = 0; i < nonZero; i++) {
        printf("%d\t%d\t%d\n", sparse[i][0], sparse[i][1], sparse[i][2]);
    }

    printf("\nTransposed matrix (%d x %d)\n", columns, rows);
    printf("Row\tColumn\tValue\n");

    for (int i = 0; i < nonZero; i++) {
        printf("%d\t%d\t%d\n",
               transpose[i][0], transpose[i][1], transpose[i][2]);
    }

    return 0;
}