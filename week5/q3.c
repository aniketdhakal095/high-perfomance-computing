#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

char *messages[3] = {NULL, NULL, NULL};
pthread_mutex_t mutexes[3]; // Mutexes for each thread
int turn = 0; // To keep track of whose turn it is

void *messenger(void *p)
{
    long tid = (long)p;
    char tmpbuf[100];

    for (int i = 0; i < 10; i++)
    {
        pthread_mutex_lock(&mutexes[tid]); // Lock this thread's mutex
        while (turn != tid) {
            pthread_mutex_unlock(&mutexes[tid]); // Unlock before waiting
            usleep(100); // Sleep briefly to prevent busy-waiting
            pthread_mutex_lock(&mutexes[tid]); // Lock again
        }

        // Sending a message
        long int dest = (tid + 1) % 3;
        sprintf(tmpbuf, "Hello from Thread %ld!", tid);
        char *msg = strdup(tmpbuf);
        messages[dest] = msg;
        printf("Thread %ld sent the message to Thread %ld\n", tid, dest);

        // Update turn to the next thread
        turn = dest;

        // Receiving a message
        printf("Thread %ld received the message '%s'\n", tid, messages[tid]);
        free(messages[tid]);
        messages[tid] = NULL;

        pthread_mutex_unlock(&mutexes[tid]); // Unlock this thread's mutex
    }
    return NULL;
}

int main()
{
    pthread_t thrID1, thrID2, thrID3;

    for (int i = 0; i < 3; i++) {
        pthread_mutex_init(&mutexes[i], NULL); // Initialize mutexes
    }

    pthread_create(&thrID1, NULL, messenger, (void *)0);
    pthread_create(&thrID2, NULL, messenger, (void *)1);
    pthread_create(&thrID3, NULL, messenger, (void *)2);
    pthread_join(thrID1, NULL);
    pthread_join(thrID2, NULL);
    pthread_join(thrID3, NULL);

    for (int i = 0; i < 3; i++) {
        pthread_mutex_destroy(&mutexes[i]); // Destroy mutexes
    }

    return 0;
}