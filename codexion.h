#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>


typedef struct  s_infos{
    int compile_time;
    int refactor_time;
    int debug_time;
} t_infos;

typedef struct s_dongle{
    int id;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} t_dongle;

typedef struct  s_coder{
    int id;
    pthread_t thread;
    t_dongle *dongle_left;
    t_dongle *dongle_right;
    t_infos *infos;
} t_coder;

typedef struct s_monitor{
    int id;
    pthread_t thread;
} t_monitor;

typedef struct s_sim{
    char ** parsed_arguments;
    t_coder ** coders;
    t_dongle ** dongles;
    t_monitor * monitor;
    t_infos * infos;
    int simulation_state;
    float start_time;
} t_sim;



int ft_atoi(char *str);
char *ft_strip(char *str);
int is_valid_nbr(char *nbr);
