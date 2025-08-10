#include <stdio.h>
#include <math.h>
#include <omp.h>

int main() {
    int i, c, isPrime;  

    omp_set_num_threads(5);

    printf("Prime numbers between 1 and 1000 are:\n");

    #pragma omp parallel for private(c, isPrime)  
    for (i = 2; i <= 1000; i++) {  
        isPrime = 1;  

        for (c = 2; c <= sqrt(i); c++) {  
            if (i % c == 0) {  // If i is divisible by any number, it is not prime
                isPrime = 0;
                break;  // No need to check further once a divisor is found
            }
        }

        if (isPrime) {
            #pragma omp critical  // Ensure that only one thread can print at a time to avoid overlapping prints
            {
                printf("Thread %d: %d\n", omp_get_thread_num(), i);  // Print the prime number and the thread number that found it
            }
        }
    }

    return 0;
}