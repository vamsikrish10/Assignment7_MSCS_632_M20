#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Calculate mean of integer array */
double calculate_mean(int *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

/* Comparison function for qsort */
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

/* Calculate median - sorts a copy of the array */
double calculate_median(int *arr, int n) {
    int *sorted = (int *)malloc(n * sizeof(int));
    memcpy(sorted, arr, n * sizeof(int));
    qsort(sorted, n, sizeof(int), compare);

    double median;
    if (n % 2 == 0) {
        median = (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;
    } else {
        median = sorted[n / 2];
    }
    free(sorted);
    return median;
}

/* Calculate mode - returns all modes and their count */
void calculate_mode(int *arr, int n) {
    int *sorted = (int *)malloc(n * sizeof(int));
    memcpy(sorted, arr, n * sizeof(int));
    qsort(sorted, n, sizeof(int), compare);

    int max_count = 1, current_count = 1;

    /* First pass: find max frequency */
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i - 1]) {
            current_count++;
            if (current_count > max_count) max_count = current_count;
        } else {
            current_count = 1;
        }
    }

    /* Second pass: print all modes */
    printf("Mode(s): ");
    current_count = 1;
    int printed = 0;
    for (int i = 1; i <= n; i++) {
        if (i < n && sorted[i] == sorted[i - 1]) {
            current_count++;
        } else {
            if (current_count == max_count) {
                if (printed) printf(", ");
                printf("%d (count: %d)", sorted[i - 1], max_count);
                printed = 1;
            }
            current_count = 1;
        }
    }
    printf("\n");
    free(sorted);
}

int main() {
    int data[] = {4, 1, 2, 2, 3, 5, 2, 4, 4, 1};
    int n = sizeof(data) / sizeof(data[0]);

    printf("=== C Procedural Statistics Calculator ===\n");
    printf("Data: ");
    for (int i = 0; i < n; i++) {
        printf("%d", data[i]);
        if (i < n - 1) printf(", ");
    }
    printf("\n\n");

    printf("Mean:   %.2f\n", calculate_mean(data, n));
    printf("Median: %.2f\n", calculate_median(data, n));
    calculate_mode(data, n);

    return 0;
}