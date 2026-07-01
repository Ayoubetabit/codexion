#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stddef.h>




typedef struct  s_philo{
    int id;
    pthread_t thread;
    pthread_mutex_t fork1;
    pthread_mutex_t fork2;    
} t_philo;

typedef struct s_fork{
    int id;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} t_fork;

int ft_atoi(char *str);
