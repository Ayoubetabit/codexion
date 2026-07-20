#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

typedef struct s_counter{
    int ctr;
    int max;
    int min;
    pthread_mutex_t mutex;
    pthread_cond_t  cond;
} t_counter;

typedef struct s_worker{
    int id;
    pthread_t thread;
    t_counter *counter;
} t_worker;
