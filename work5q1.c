#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>

#define num_thread 3

int counter = 0;
sem_t counter_sem;
sem_t barrier_sem;

void* func(void *args){
    int *thread_id = (int*)args;
    printf("Thread %d is doing sum work before the barrier.\n", *thread_id);
    sleep(1); // Simulate some work

    sem_wait(&counter_sem);
    counter++;
    int i;
    if (counter == num_thread) {
        printf("Thread %d is releasing the barrier.\n", *thread_id);
        for (i = 0; i < num_thread; i++) {
            sem_post(&barrier_sem);
        }
    }
    sem_post(&counter_sem);

    sem_wait(&barrier_sem);
    printf("Thread %d has crossed the barrier.\n", *thread_id);
    return NULL;
}

int main(){
    pthread_t threads[num_thread];
    int thread_ids[num_thread];

    // Initialize semaphores
    sem_init(&counter_sem, 0, 1);  // Mutex to protect counter
    sem_init(&barrier_sem, 0, 0);  // Barrier semaphore, initially 0
	int i;
    for (i = 0; i < num_thread; i++) {
        thread_ids[i] = i + 1; // Assigning unique thread IDs
        pthread_create(&threads[i], NULL, func, &thread_ids[i]);
    }
	
    // Wait for all threads to finish
    for (i = 0; i < num_thread; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up semaphores
    sem_destroy(&counter_sem);
    sem_destroy(&barrier_sem);

    return 0;
}