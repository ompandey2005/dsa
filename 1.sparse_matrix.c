#include <stdio.h>

int main() {
    int a[10][10], s[100][3], t[100][3];
    int r, c, i, j, k = 1, n = 0;

    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);

    printf("Enter matrix elements:\n");

    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            scanf("%d", &a[i][j]);

            if (a[i][j] != 0) {
                s[k][0] = i;
                s[k][1] = j;
                s[k][2] = a[i][j];
                k++;
                n++;
            }
        }
    }

    // Store matrix information
    s[0][0] = r;
    s[0][1] = c;
    s[0][2] = n;

    printf("\nSparse Matrix:\n");
    for (i = 0; i <= n; i++) {
        printf("%d %d %d\n", s[i][0], s[i][1], s[i][2]);
    }

    // Transpose
    t[0][0] = c;
    t[0][1] = r;
    t[0][2] = n;

    k = 1;

    for (i = 0; i < c; i++) {
        for (j = 1; j <= n; j++) {
            if (s[j][1] == i) {
                t[k][0] = s[j][1];
                t[k][1] = s[j][0];
                t[k][2] = s[j][2];
                k++;
            }
        }
    }

    printf("\nTranspose of Sparse Matrix:\n");
    for (i = 0; i <= n; i++) {
        printf("%d %d %d\n", t[i][0], t[i][1], t[i][2]);
    }

    return 0;
}
