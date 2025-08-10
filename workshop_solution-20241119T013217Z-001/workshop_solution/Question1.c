#include <stdio.h>
#include <pthread.h>

#define matrix_size 2 // Defining the size of the matrix

// Initializing matrices A and B
int A[matrix_size][matrix_size]={{1,2},{3,4}};
int B[matrix_size][matrix_size]={{1,2},{3,4}};
// Resultant matrix C to store the product of A and B
int C[matrix_size][matrix_size];

// Structure to pass row and column info to threads
typedef struct {
    int row;    // Row index for the resultant matrix
    int column; // Column index for the resultant matrix
} ThreadData;

// Function to be executed by each thread
void *calculate(void *p) {
    ThreadData *data = (ThreadData*)p; // Cast the argument to ThreadData
    int k;
    int row = data->row;       // Get the row index
    int column = data->column; // Get the column index
    C[row][column] = 0;        // Initialize the cell in matrix C

    // Calculate the value for C[row][column]
    for (k = 0; k < matrix_size; k++) {
        C[row][column] += A[row][k] * B[k][column]; // Perform multiplication and sum
    }
    return NULL; // Exit the thread
}

int main() {
    pthread_t threads[matrix_size * matrix_size]; // Array to hold thread identifiers
    ThreadData thread_data[matrix_size * matrix_size]; // Array to hold data for each thread
    int i, j, thread_index = 0;

    // Create threads for each element in the resultant matrix
    for (i = 0; i < matrix_size; i++) {
        for (j = 0; j < matrix_size; j++) {
            thread_data[thread_index].row = i;     // Set the row index
            thread_data[thread_index].column = j;  // Set the column index
            pthread_create(&threads[thread_index], NULL, calculate, &thread_data[thread_index]); // Create thread
            thread_index++; // Move to the next thread index
        }
    }

    // Wait for all threads to finish execution
    for (i = 0; i < matrix_size * matrix_size; i++) {
        pthread_join(threads[i], NULL); // Join each thread
    }

    // Print the resultant matrix
    printf("Resultant Matrix:\n");
    for (i = 0; i < matrix_size; i++) {
        for (j = 0; j < matrix_size; j++) {
            printf("%d ", C[i][j]); // Print each element in the resultant matrix
        }
        printf("\n"); // New line after each row
    }

    return 0; // Exit the program
}