#include <stdio.h>
#include <omp.h>

int main() {
    
    // Display final value of shared_var after parallel region
    printf("\nAfter parallel region, value of shared_var: %d\n", shared_var);

    return 0;
}
