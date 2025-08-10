#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

char *messages[3] = {NULL, NULL, NULL};

void messenger(int tid)
{
    char tmpbuf[100];

    for (int i = 0; i < 10; i++)
    {
        /* Sending a message */
        int dest = (tid + 1) % 3;
        sprintf(tmpbuf, "Hello from Thread %d!", tid);
        char *msg = strdup(tmpbuf);
        messages[dest] = msg;
        printf("Thread %d sent the message to Thread %d\n", tid, dest);

        /* Receiving a message */
        while (messages[tid] == NULL)
            ; // Busy wait for the message to arrive

        printf("Thread %d received the message '%s'\n", tid, messages[tid]);
        free(messages[tid]);
        messages[tid] = NULL;
    }
}

int main()
{
    #pragma omp parallel num_threads(3)
    {
        int tid = omp_get_thread_num();
        messenger(tid);
    }

    return 0;
}
