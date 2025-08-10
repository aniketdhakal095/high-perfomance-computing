#include <stdio.h>
#include <omp.h>

void main() {
    int i, c;
    printf("Prime numbers between 1 and 1000 are:\n");

    #pragma omp parallel for private(c)
    for (i = 2; i <= 1000; i++) { // Start from 2 since 1 is not a prime number
        int is_prime = 1; // Flag to determine if a number is prime
        for (c = 2; c <= i - 1; c++) {
            if (i % c == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) {
            #pragma omp critical
            printf("%d\n", i);
        }
    }
}