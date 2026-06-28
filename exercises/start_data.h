#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

typedef struct s_counter{
    int ctr;
    int max;
    int min;
    pthread_mutex_t mutex;
} t_counter;

typedef struct s_worker{
    int id;
    pthread_t thread;
    t_counter *counter;
} t_worker;
