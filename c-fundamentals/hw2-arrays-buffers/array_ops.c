//claude: 474

#include <stdio.h>
#include "hwlib.h"

// TODO: Implement int sum_array(const int* arr, int size)
int sum_array(const int* arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += *(arr + i);  // pointer arithmetic instead of arr[i]
    }
    return sum;
}

// TODO: Implement int find_max(const int* arr, int size)
int find_max(const int* arr, int size) {
    int max = *arr;  // start with first element
    for (int i = 1; i < size; i++) {
        if (*(arr + i) > max) {
            max = *(arr + i);
        }
    }
    return max;
}

// TODO: Implement int filter_positive(const int* in, int* out, int size)
int filter_positive(const int* in, int* out, int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (*(in + i) > 0) {
            *(out + count) = *(in + i);
            count++;
        }
    }
    return count;
}

// TODO: Implement int find_max_offset(const int* arr, int size, int offset)
int find_max_offset(const int* arr, int size, int offset) {
    int max = *arr;  // index 0 is always the first candidate
    for (int i = offset; i < size; i += offset) {
        if (*(arr + i) > max) {
            max = *(arr + i);
        }
    }
    return max;
}


void run_array_ops() {
    // TODO: declare array
    int arr[] = {1, -2, 3, -4, 5, -6};
    int size = 6;

    // printf("Original array: ");
    printf("Original array: ");

    // TODO: Print out contents of original array
    for (int i = 0; i < size; i++) {
        printf("%d ", *(arr + i));  // pointer arithmetic instead of arr[i]
    }
    printf("\n");

    // TODO: Call and print results from sum_array, find_max, filter_positive, and find_max_offset
    printf("Sum = %d\n", sum_array(arr, size));
    printf("Max = %d\n", find_max(arr, size));

    int filtered[6];
    int count = filter_positive(arr, filtered, size);
    printf("Filtered positives (%d): ", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", *(filtered + i));
    }
    printf("\n");

    printf("Max with offset 2: %d\n", find_max_offset(arr, size, 2));

}
