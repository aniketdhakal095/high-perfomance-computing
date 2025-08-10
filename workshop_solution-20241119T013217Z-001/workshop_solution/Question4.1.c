#include <stdio.h>
#include <pthread.h>

#define MAX 10000 // Define the upper limit for prime number generation

// Structure to hold the range of numbers and thread ID for each thread
typedef struct {
    int start;     // Starting number for this thread's range
    int end;       // Ending number for this thread's range
    int threadid;  // Unique ID for the thread
} threaddata;

int total_prime_count = 0;  // Shared variable to track the total number of primes found
pthread_mutex_t lock;        // Mutex to protect access to total_prime_count

// Function executed by the thread to find and print prime numbers
void *print_primes(void *p) {
    threaddata *range = (threaddata*)p; // Cast the argument to threaddata
    int i, c;

    // Iterate through the specified range to find prime numbers
    for (i = range->start; i <= range->end; i++) {
        pthread_mutex_lock(&lock);  // Lock before checking or updating total_prime_count
        // Check if 5 primes have already been found
        if (total_prime_count >= 5) {
            pthread_mutex_unlock(&lock);  // Unlock before exiting
            pthread_exit(NULL);  // Exit if 5 primes have already been found
        }
        pthread_mutex_unlock(&lock); // Unlock after checking

        // Check if the current number is prime
        for (c = 2; c <= i - 1; c++) {
            if (i % c == 0) {
                break; // Not a prime number
            }
        }
        // If c equals i and i is greater than 1, it's a prime number
        if (c == i && i > 1) {
            printf("Thread ID: %d, Prime number: %d\n", range->threadid, i); // Print the prime number

            pthread_mutex_lock(&lock); // Lock before updating the total_prime_count
            total_prime_count++; // Increment the total prime count
            // Check if this is the 5th prime
            if (total_prime_count >= 5) {
                pthread_mutex_unlock(&lock); // Unlock and exit if 5th prime found
                pthread_exit(NULL);  
            }
            pthread_mutex_unlock(&lock); // Unlock after updating
        }
    }

    pthread_exit(NULL); // Exit the thread
}

int main() {
    pthread_t thread; // Thread identifier
    threaddata range; // Data structure to hold thread range
    pthread_mutex_init(&lock, NULL); // Initialize the mutex

    range.start = 1;  // Starting number to check for primes
    range.end = MAX;  // End number (MAX is 10000 in this case)
    range.threadid = 1;  // Only one thread, so thread ID is 1

    // Create a single thread to find prime numbers
    pthread_create(&thread, NULL, print_primes, &range);

    // Wait until the 5th prime number is found, then cancel the thread
    while (total_prime_count < 5) {
        // Main thread waits for the 5th prime number to be found
    }

    // After 5 primes are found, cancel the thread
    pthread_cancel(thread);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    pthread_mutex_destroy(&lock); // Clean up the mutex
    printf("Program terminated after finding 5 prime numbers.\n");

    return 0; // Exit the program
}