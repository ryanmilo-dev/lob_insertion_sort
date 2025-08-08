#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

// Helper function to generate a shuffled array of indices
void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }
}

// Find min and max in an array of given length
void find_min_max(const int *arr, int len, int *min, int *max) {
    *min = INT_MAX;
    *max = INT_MIN;
    for (int i = 0; i < len; ++i) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

// The guided insertion sort function
void guided_insertion_sort(const int *src, int n, int *dst) {
    int *indices = malloc(n * sizeof(int));
    if (!indices) { fprintf(stderr, "Memory error\n"); exit(1); }

    for (int i = 0; i < n; ++i) indices[i] = i;
    shuffle(indices, n);

    int dst_len = 0;
    int min_val = INT_MAX, max_val = INT_MIN;
    for (int k = 0; k < n; ++k) {
        int idx = indices[k];
        int value = src[idx];

        if (dst_len == 0) {
            dst[0] = value;
            dst_len = 1;
            min_val = max_val = value;
            continue;
        }

        // Use stored min/max for ratio
        int diff = (max_val != min_val) ? (max_val - min_val) : 1;
        double ratio = (double)(value - min_val) / diff;
        int approx_idx = (int)(ratio * dst_len);
        if (approx_idx < 0) approx_idx = 0;
        if (approx_idx > dst_len) approx_idx = dst_len;

        // Binary search for actual insert index
        int left = 0, right = dst_len;
        int insert_pos = approx_idx;

        // Standard binary search in [left, right)
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (dst[mid] < value)
                left = mid + 1;
            else
                right = mid;
        }
        insert_pos = left;

        // Insert at insert_pos
        for (int j = dst_len; j > insert_pos; --j) dst[j] = dst[j-1];
        dst[insert_pos] = value;
        dst_len++;

        // Update min and max
        if (value < min_val) min_val = value;
        if (value > max_val) max_val = value;
    }
    free(indices);
}

// For comparison: use the standard qsort
int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

// Utility to print array
void print_array(const int *arr, int n) {
    for (int i = 0; i < n; ++i) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    // Example/test: increase n for benchmarks
    int n = 11000;
    int *arr = malloc(n * sizeof(int));
    int *out1 = malloc(n * sizeof(int));
    int *out2 = malloc(n * sizeof(int));

    srand((unsigned int)time(NULL));
    for (int i = 0; i < n; ++i) arr[i] = rand() % 10000;

    // Time guided_insertion_sort
    clock_t t1 = clock();
    guided_insertion_sort(arr, n, out1);
    clock_t t2 = clock();
    double time_guided = (double)(t2 - t1) / CLOCKS_PER_SEC;

    // Time qsort
    for (int i = 0; i < n; ++i) out2[i] = arr[i]; // Copy original
    clock_t t3 = clock();
    qsort(out2, n, sizeof(int), cmp_int);
    clock_t t4 = clock();
    double time_qsort = (double)(t4 - t3) / CLOCKS_PER_SEC;

    // Verify equality
    int ok = 1;
    for (int i = 0; i < n; ++i) if (out1[i] != out2[i]) ok = 0;

    printf("guided_insertion_sort time: %.10f sec\n", time_guided);
    printf("qsort (stdlib) time:        %.10f sec\n", time_qsort);
    printf("Are outputs equal? %s\n", ok ? "Yes" : "No");

    // Uncomment to print sorted arrays:
    // print_array(out1, n);
    // print_array(out2, n);

    free(arr); free(out1); free(out2);
    return 0;
}
