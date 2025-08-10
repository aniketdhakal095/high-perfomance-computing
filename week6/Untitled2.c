#include <stdio.h>
#include <omp.h>

int main() {
    int shared_var = 10;
    int private_var = 0;

    #pragma omp parallel private(private_var) shared(shared_var)
    {
        int thread_id = omp_get_thread_num();
        private_var = thread_id;

        #pragma omp critical
        {
            shared_var += thread_id;
        }

        printf("Thread: %d private_var: %d shared_var: %d\n", thread_id, private_var, shared_var);
    }

    return 0;
}