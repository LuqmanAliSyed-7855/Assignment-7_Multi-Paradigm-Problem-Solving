// Include standard I/O functions such as printf and scanf
#include <stdio.h>    

// Include general utilities such as malloc and free
#include <stdlib.h>   

// Function to compute average of an integer array
double calculate_mean(const int *arr, int n) {           
    // Variable to accumulate the sum of elements
    double sum = 0.0;                                     
    // Loop through each element in the array
    for (int i = 0; i < n; i++) {                         
        // Add current element to sum
        sum += arr[i];                                    
    }
    // Return the average as a double
    return sum / n;                                       
}

// Function to swap two integers (used by bubble sort)
static void swap(int *a, int *b) {                        
    // Temporarily store the first value
    int t = *a;                                           
    // Assign second value to first
    *a = *b;                                              
    // Assign stored value to second
    *b = t;                                               
}

// Function to sort an array in ascending order using bubble sort
void sort_array(int *arr, int n) {                        
    // Outer loop runs n-1 times
    for (int i = 0; i < n - 1; i++) {                     
        // Inner loop decreases in range each pass
        for (int j = 0; j < n - i - 1; j++) {             
            // If elements are in wrong order, swap them
            if (arr[j] > arr[j + 1]) {                    
                swap(&arr[j], &arr[j + 1]);               
            }
        }
    }
}

// Function to calculate median of an integer array without altering the original
double calculate_median(const int *arr, int n) {          
    // Allocate memory for a copy of the array
    int *copy = (int *)malloc(n * sizeof(int));           
    // Copy elements from original array to copy
    for (int i = 0; i < n; i++) copy[i] = arr[i];         
    // Sort the copied array
    sort_array(copy, n);                                  
    // Variable to hold median
    double med;                                           
    // If number of elements is even
    if (n % 2 == 0) {                                     
        // Median is the average of two middle values
        med = (copy[n / 2 - 1] + copy[n / 2]) / 2.0;      
    } 
    // If number of elements is odd
    else {                                                
        // Median is the middle element
        med = copy[n / 2];                                
    }
    // Free the memory allocated for copy
    free(copy);                                           
    // Return the calculated median
    return med;                                           
}

// Function to calculate mode(s) of an integer array
int calculate_modes(const int *arr, int n, int *modes_out) { 
    // Allocate a copy of the array for sorting
    int *copy = (int *)malloc(n * sizeof(int));           
    // Copy elements into the working array
    for (int i = 0; i < n; i++) copy[i] = arr[i];         
    // Sort the working copy
    sort_array(copy, n);                                  

    // Track maximum frequency found
    int max_count = 1;                                    
    // Track current frequency count
    int curr_count = 1;                                   
    // Loop through sorted array to find maximum frequency
    for (int i = 1; i < n; i++) {                         
        // If same as previous element, increase count
        if (copy[i] == copy[i - 1]) {                     
            curr_count++;                                 
        } 
        // If different, check and reset count
        else {                                            
            if (curr_count > max_count) max_count = curr_count; 
            curr_count = 1;                               
        }
    }
    // Final check after loop ends
    if (curr_count > max_count) max_count = curr_count;   

    // Count of modes found so far
    int out_count = 0;                                    
    // Reset count for second pass
    curr_count = 1;                                       
    // Loop again to collect all modes
    for (int i = 1; i < n; i++) {                         
        if (copy[i] == copy[i - 1]) {                     
            curr_count++;                                 
        } 
        else {                                            
            if (curr_count == max_count) {                
                // Store mode value in output array
                modes_out[out_count++] = copy[i - 1];     
            }
            curr_count = 1;                               
        }
    }
    // Handle the last run in array
    if (curr_count == max_count) {                        
        modes_out[out_count++] = copy[n - 1];             
    }

    // Free working copy
    free(copy);                                           
    // Return total number of modes found
    return out_count;                                     
}

// Main function - program entry point
int main(void) {                                          
    // Declare and initialize sample array
    int data[] = {4, 2, 5, 2, 3, 2, 8, 5, 5};             
    // Find the number of elements in the array
    int n = (int)(sizeof(data) / sizeof(data[0]));        

    // Calculate mean
    double mean = calculate_mean(data, n);                
    // Calculate median
    double median = calculate_median(data, n);            

    // Allocate memory for storing modes
    int *modes = (int *)malloc(n * sizeof(int));          
    // Get the modes and the count
    int mode_count = calculate_modes(data, n, modes);     

    // Print the mean
    printf("Mean: %.2f\n", mean);                         
    // Print the median
    printf("Median: %.2f\n", median);                     
    // Print all modes
    printf("Mode(s): ");                                  
    for (int i = 0; i < mode_count; i++) {                
        printf("%d", modes[i]);                           
        if (i + 1 < mode_count) printf(", ");             
    }
    // Print newline after modes
    printf("\n");                                         

    // Free memory allocated for modes
    free(modes);                                          
    // End program successfully
    return 0;                                             
}

 
