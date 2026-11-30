#include <stdio.h>

int main() {
    int m = 10;
    int n = 10;
    int array[10][10] = {
        { 40,  12,  10,   8,  50,  22,  20,   7,  30,  11},
        {  5,  18,   4,   3,   9,   1,   8,  18,   2,  10},
        {  2,   8,  -5,   7,   4,   5,   6,   9,   0,  12},
        {  0,  -1,   3,  14,   8,   4,   2,   9,   3,  12},
        {  5,   6,   7,   8,  -2,   1,   3,   1,   4,  15},
        {  4,   3,   2,   1,   0,  31,   8,   2,   5,  15},
        {  9,   2,   1,   4,   5,   6,   6,   3,   6,  15},
        {  1,   1,   2,   2,   3,   3,   4, -10,   7,  18},
        {  0,   5,   2,   9,   1,   8,   4,   6,  25,  20},
        {  2,   2,   4,   5,   6,   7,   8,   9,   9,  -8}
    };

    printf("Initial matrix:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", array[i][j]);
        }
        printf("\n");
    }

    for (int i = 2; i < n; i += 2) {
        int key = array[0][i];
        int j = 0;
        while (j < i && array[0][j] <= key) {
            j += 2;
        }
        if (j < i) {
            for (int k = i; k > j; k -= 2) {
                array[0][k] = array[0][k - 2];
            }
            array[0][j] = key;
        }
    }

    printf("\nMatrix after sorting odd positions of the first row:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d ", array[i][j]);
        }
        printf("\n");
    }

    return 0;
}