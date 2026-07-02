#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stddef.h>


typedef struct  s_infos{
    int compile_time;
    int refactor_time;
    int debug_time;
} t_infos;

typedef struct  s_coder{
    int id;
    pthread_t thread;
    t_dongle *dongle_left;
    t_dongle *dongle_right;
    t_infos *infos;
} t_coder;

typedef struct s_dongle{
    int id;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} t_dongle;

int ft_atoi(char *str);
