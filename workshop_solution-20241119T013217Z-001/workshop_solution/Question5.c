#include <stdio.h>
#include <pthread.h>

#define NUM_ACCOUNTS 10 // Define the number of bank accounts

// Structure to represent a bank account
typedef struct {
    int accountNumber;         // Account identifier
    double balance;            // Current balance of the account
    pthread_mutex_t lock;      // Mutex to protect balance updates
} Account;

Account accounts[NUM_ACCOUNTS]; // Array of accounts

// Function to withdraw money from an account
void *withdraw(void *p) {
    int accountId = *(int *)p;   // Get the account ID from the argument
    double amount = 100;          // Withdraw amount

    // Lock the account before updating the balance
    pthread_mutex_lock(&accounts[accountId].lock);
    accounts[accountId].balance -= amount; // Update the balance
    printf("Withdrawn %.2f from Account %d. New balance = %.2f\n", amount, accountId, accounts[accountId].balance);
    pthread_mutex_unlock(&accounts[accountId].lock); // Unlock after update
    return NULL; // Exit the thread
}

// Function to deposit money into an account
void *deposit(void *p) {
    int accountId = *(int *)p;   // Get the account ID from the argument
    double amount = 100;          // Deposit amount

    // Lock the account before updating the balance
    pthread_mutex_lock(&accounts[accountId].lock);
    accounts[accountId].balance += amount; // Update the balance
    printf("Deposited %.2f into Account %d. New balance = %.2f\n", amount, accountId, accounts[accountId].balance);
    pthread_mutex_unlock(&accounts[accountId].lock); // Unlock after update
    return NULL; // Exit the thread
}

int main() {
    pthread_t threads[20]; // Array to hold thread identifiers
    int ids[NUM_ACCOUNTS], i;

    // Initialize accounts with some starting balances and mutexes
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].accountNumber = i; // Set account number
        accounts[i].balance = 1000;     // Initial balance for each account
        pthread_mutex_init(&accounts[i].lock, NULL); // Initialize mutex for each account
    }

    // Create multiple threads to simulate transactions on the same account
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        ids[i] = i; // Store the account ID
        pthread_create(&threads[i], NULL, withdraw, &ids[i]);   // Create withdrawal thread
        pthread_create(&threads[i + NUM_ACCOUNTS], NULL, deposit, &ids[i]); // Create deposit thread
    }

    // Wait for all threads to finish
    for (i = 0; i < 2 * NUM_ACCOUNTS; i++) {
        pthread_join(threads[i], NULL); // Join each thread
    }

    // Print final balance for each account
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        printf("Account %d final balance = %.2f\n", i, accounts[i].balance);
    }

    // Destroy mutexes for each account to free resources
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        pthread_mutex_destroy(&accounts[i].lock);
    }

    return 0; // Exit the program
}