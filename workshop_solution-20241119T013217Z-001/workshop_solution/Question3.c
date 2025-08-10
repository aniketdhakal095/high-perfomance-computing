#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 10000 // Define the upper limit for prime number generation

// Structure to hold the range of numbers and thread ID for each thread
typedef struct {
    int start;     // Starting number for this thread's range
    int end;       // Ending number for this thread's range
    int threadid;  // Unique ID for the thread
} threaddata;

// Function executed by each thread to find and print prime numbers
void *print_primes(void *p) {
    threaddata *range = (threaddata*)p; // Cast the argument to threaddata
    int i, c, prime_count = 0; // Initialize counter for prime numbers

    // Iterate through the range to find prime numbers
    for (i = range->start; i <= range->end; i++) {
        // Check if the number is prime
        for (c = 2; c <= i - 1; c++) {
            if (i % c == 0) {
                break; // Not a prime number
            }
        }
        // If c equals i and i is greater than 1, it's a prime number
        if (c == i && i > 1) {
            printf("Thread ID: %d, Prime number: %d\n", range->threadid, i); // Print the prime number
            prime_count++; // Increment the prime counter
        }
    }

    // Allocate memory to return the count of prime numbers found
    int *result = malloc(sizeof(int));
    *result = prime_count; // Store the count in the allocated memory
    pthread_exit(result); // Exit the thread and return the result
}

int main() {
    int noofthreads; // Variable to store the number of threads
    printf("Enter the number of threads: ");
    scanf("%d", &noofthreads); // Get user input for number of threads

    // Validate the number of threads
    if (noofthreads < 1) {
        printf("Number of threads should be at least 1.\n");
        return 1; // Exit if the input is invalid
    }

    pthread_t threads[noofthreads]; // Array to hold thread identifiers
    threaddata ranges[noofthreads]; // Array to hold data for each thread

    int range_size = MAX / noofthreads; // Calculate the size of each thread's range
    int start = 1; // Starting point for the range
    int i;

    // Create threads and assign ranges
    for (i = 0; i < noofthreads; i++) {
        ranges[i].start = start; // Set the starting number for this thread
        if (i == noofthreads - 1) {
            ranges[i].end = MAX; // Last thread takes all remaining numbers up to MAX
        } else {
            ranges[i].end = start + range_size - 1; // Set the ending number for this thread
        }
        ranges[i].threadid = i + 1; // Assign a unique thread ID
        start = ranges[i].end + 1; // Update start for the next thread

        // Create a new thread
        pthread_create(&threads[i], NULL, print_primes, &ranges[i]);
    }

    // Collect and print the results from each thread
    for (i = 0; i < noofthreads; i++) {
        int *prime_count; // Pointer to hold the prime count returned by the thread
        pthread_join(threads[i], (void **)&prime_count); // Wait for the thread to finish and get the result
        printf("Thread ID: %d found %d prime numbers\n", i + 1, *prime_count); // Print the count of primes found
        free(prime_count); // Free the memory allocated in print_primes
    }

    return 0; // Exit the program
}