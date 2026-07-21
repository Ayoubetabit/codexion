#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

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

typedef struct  s_srbay
{
    int id;
    pthread_t thread;
    pthread_cond_t cond;
    pthread_mutex_t chose;
}t_srbay;


typedef struct s_costumer{
    int id;
    pthread_t thread;
    long long reading_menu;
    t_srbay *srbay;
} t_costumer;
