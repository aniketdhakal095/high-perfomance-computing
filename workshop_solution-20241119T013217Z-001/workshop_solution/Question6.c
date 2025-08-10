#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <windows.h> // Include Windows-specific headers for sleep
#define NUM_USERS 3 // Define the number of users

sem_t printers; // Semaphore to control access to printers

// Function executed by each user thread
void *user(void *arg) {
    int user_id = *(int *)arg; // Get the user ID from the argument
    printf("User %d is trying to print...\n", user_id);
    
    sem_wait(&printers); // Wait for access to a printer
    printf("User %d is now printing...\n", user_id);
    sleep(2); // Simulate printing time
    printf("User %d has finished printing.\n", user_id);
    
    sem_post(&printers); // Release the printer
    return NULL; // Exit the thread
}

int main() {
    pthread_t threads[NUM_USERS]; // Array to hold thread identifiers
    int user_ids[NUM_USERS]; // Array to hold user IDs
    int i;

    // Initialize the semaphore with a value of 2 (two printers available)
    sem_init(&printers, 0, 2);
    
    // Create user threads
    for (i = 0; i < NUM_USERS; i++) {
        user_ids[i] = i + 1; // Assign user ID (1, 2, 3)
        pthread_create(&threads[i], NULL, user, &user_ids[i]); // Create a thread for each user
    }

    // Wait for all user threads to finish
    for (i = 0; i < NUM_USERS; i++) {
        pthread_join(threads[i], NULL); // Join each thread
    }

    sem_destroy(&printers); // Clean up the semaphore
    return 0; // Exit the program
}