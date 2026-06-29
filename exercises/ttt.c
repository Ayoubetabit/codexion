#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

// Shared resources
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond  = PTHREAD_COND_INITIALIZER;
int             is_ready = 0; // The condition we are checking

void *worker_routine(void *arg)
{
    (void)arg;
    printf("[Worker] Thread started. Checking if data is ready...\n");

    // 1. Lock the mutex before checking the shared state
    pthread_mutex_lock(&mutex);

    // 2. ALWAYS use a 'while' loop to check the condition, not an 'if'
    while (is_ready == 0)
    {
        printf("[Worker] Data not ready. Going to sleep and releasing mutex...\n");
        
        // This puts the thread to sleep AND unlocks the mutex automatically
        pthread_cond_wait(&cond, &mutex);
        
        // When woken up, the worker automatically re-locks the mutex before waking up completely
        printf("[Worker] Woken up! Re-checking the condition...\n");
    }

    // 3. The condition is met, we still hold the mutex lock here
    printf("[Worker] Condition met (is_ready = %d)! Performing work...\n", is_ready);

    // 4. Unlock when done
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *master_routine(void *arg)
{
    (void)arg;
    printf("[Master] Thread started. Preparing data (simulating with 2s sleep)...\n");
    sleep(2);

    // 1. Lock the mutex to safely change the shared state
    pthread_mutex_lock(&mutex);
    
    is_ready = 1; // Change the state
    printf("[Master] Data is ready! Signaling the worker thread...\n");

    // 2. Signal the waiting thread
    pthread_cond_signal(&cond);

    // 3. Unlock the mutex so the worker can actually acquire it and proceed
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(void)
{
    pthread_t worker_tid, master_tid;

    pthread_create(&worker_tid, NULL, worker_routine, NULL);
    // Give the worker a slight head start to ensure it goes to sleep first
    usleep(50000);
    pthread_create(&master_tid, NULL, master_routine, NULL);

    pthread_join(worker_tid, NULL);
    pthread_join(master_tid, NULL);

    // Clean up primitives
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    printf("[Main] Program finished successfully.\n");
    return 0;
}

