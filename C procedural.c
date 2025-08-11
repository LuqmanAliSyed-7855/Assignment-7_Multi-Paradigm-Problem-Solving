#include <stdio.h>    // Include standard I/O functions (printf, etc.)
#include <stdlib.h>   // Include general utilities (e.g., malloc, free)

// calculate_mean: compute average of an integer array
double calculate_mean(const int *arr, int n) {           // Function takes a pointer to int array and its length
    double sum = 0.0;                                     // Accumulator for sum
    for (int i = 0; i < n; i++) {                         // Loop through all elements
        sum += arr[i];                                    // Add current element to sum
    }
    return sum / n;                                       // Return average as double
}

// swap: helper to exchange two integers (used by bubble sort)
static void swap(int *a, int *b) {                        // Takes addresses of two integers
    int t = *a;                                           // Store first value temporarily
    *a = *b;                                              // Assign second value into first
    *b = t;                                               // Put temporary (original first) into second
}

// sort_array: in-place ascending bubble sort
void sort_array(int *arr, int n) {                        // Sorts the given array of length n
    for (int i = 0; i < n - 1; i++) {                     // Outer pass from 0 to n-2
        for (int j = 0; j < n - i - 1; j++) {             // Inner pass shrinks as largest bubbles to the end
            if (arr[j] > arr[j + 1]) {                    // If adjacent pair out of order
                swap(&arr[j], &arr[j + 1]);               // Swap them
            }
        }
    }
}

// calculate_median: median of integer array (makes a copy to avoid mutating input)
double calculate_median(const int *arr, int n) {          // Returns median as double
    int *copy = (int *)malloc(n * sizeof(int));           // Allocate copy to sort without changing original
    for (int i = 0; i < n; i++) copy[i] = arr[i];         // Copy elements one by one
    sort_array(copy, n);                                  // Sort the copied array
    double med;                                           // Variable to hold median
    if (n % 2 == 0) {                                     // If even number of elements
        med = (copy[n / 2 - 1] + copy[n / 2]) / 2.0;      // Average of two middle values
    } else {                                              // If odd number of elements
        med = copy[n / 2];                                // Middle element directly
    }
    free(copy);                                           // Free allocated memory
    return med;                                           // Return computed median
}

// calculate_modes: compute all modes (most frequent values) into modes_out; return count
int calculate_modes(const int *arr, int n, int *modes_out) { // modes_out must have capacity at least n
    int *copy = (int *)malloc(n * sizeof(int));           // Allocate a working copy for sorting
    for (int i = 0; i < n; i++) copy[i] = arr[i];         // Copy input array
    sort_array(copy, n);                                  // Sort to group equal values together

    int max_count = 1;                                    // Track maximum frequency seen so far
    int curr_count = 1;                                   // Current run length
    // First pass: determine max_count
    for (int i = 1; i < n; i++) {                         // Iterate through sorted values
        if (copy[i] == copy[i - 1]) {                     // If same as previous, extend run
            curr_count++;                                 // Increment current count
        } else {                                          // Run ended
            if (curr_count > max_count) max_count = curr_count; // Update maximum if needed
            curr_count = 1;                               // Reset for new value
        }
    }
    if (curr_count > max_count) max_count = curr_count;   // Account for final run

    int out_count = 0;                                    // Number of modes written to modes_out
    curr_count = 1;                                       // Reset current count for second pass
    // Second pass: collect all values whose run length equals max_count
    for (int i = 1; i < n; i++) {                         // Iterate again to detect runs
        if (copy[i] == copy[i - 1]) {                     // Extend run if same value
            curr_count++;                                  // Increment run length
        } else {                                          // Run ended; check if it was a mode
            if (curr_count == max_count) {                // If this run matches max frequency
                modes_out[out_count++] = copy[i - 1];     // Add value to modes_out
            }
            curr_count = 1;                               // Reset for next value
        }
    }
    if (curr_count == max_count) {                        // Handle last run after loop
        modes_out[out_count++] = copy[n - 1];             // Add last value if it is a mode
    }

    free(copy);                                           // Free working copy
    return out_count;                                     // Return number of modes collected
}

int main(void) {                                          // Program entry point
    int data[] = {4, 2, 5, 2, 3, 2, 8, 5, 5};             // Sample input array
    int n = (int)(sizeof(data) / sizeof(data[0]));        // Compute number of elements

    double mean = calculate_mean(data, n);                // Compute mean
    double median = calculate_median(data, n);            // Compute median

    int *modes = (int *)malloc(n * sizeof(int));          // Allocate buffer to hold modes
    int mode_count = calculate_modes(data, n, modes);     // Fill modes buffer and get count

    printf("Mean: %.2f\n", mean);                         // Print mean to two decimals
    printf("Median: %.2f\n", median);                     // Print median to two decimals
    printf("Mode(s): ");                                  // Label for modes
    for (int i = 0; i < mode_count; i++) {                // Loop through modes
        printf("%d", modes[i]);                           // Print each mode value
        if (i + 1 < mode_count) printf(", ");             // Print separator if not last
    }
    printf("\n");                                         // End line after modes

    free(modes);                                          // Free modes buffer
    return 0;                                             // Exit with success status
}
