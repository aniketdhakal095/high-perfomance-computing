#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

char *messages[3] = {NULL, NULL, NULL};
sem_t sem_send[3], sem_receive[3];

void *messenger(void *p)
{
  long tid = (long)p;
  char tmpbuf[100];

  for (int i = 0; i < 10; i++)
  {
    /* Sending a message */
    long int dest = (tid + 1) % 3;
    sprintf(tmpbuf, "Hello from Thread %ld!", tid);
    char *msg = strdup(tmpbuf);

    sem_wait(&sem_send[dest]);
    messages[dest] = msg;
    printf("Thread %ld sent the message to Thread %ld\n", tid, dest);
    sem_post(&sem_receive[dest]);

    /* Receiving a message */
    sem_wait(&sem_receive[tid]);
    printf("Thread %ld received the message '%s'\n", tid, messages[tid]);
    free(messages[tid]);
    messages[tid] = NULL;
    sem_post(&sem_send[tid]);
  }
  return NULL;
}

void main()
{
  pthread_t thrID1, thrID2, thrID3;

  for (int i = 0; i < 3; i++)
  {
    sem_init(&sem_send[i], 0, 1);
    sem_init(&sem_receive[i], 0, 0);
  }

  pthread_create(&thrID1, NULL, messenger, (void *)0);
  pthread_create(&thrID2, NULL, messenger, (void *)1);
  pthread_create(&thrID3, NULL, messenger, (void *)2);

  pthread_join(thrID1, NULL);
  pthread_join(thrID2, NULL);
  pthread_join(thrID3, NULL);

  for (int i = 0; i < 3; i++)
  {
    sem_destroy(&sem_send[i]);
    sem_destroy(&sem_receive[i]);
  }
}
